from __future__ import annotations

import os
import subprocess
from dataclasses import dataclass
from pathlib import Path
from typing import Optional

PROJECT_ROOT = Path(__file__).resolve().parent.parent

CANDIDATE_EXE_PATHS = [
    "build/arabic_compiler.exe",
    "build/Debug/arabic_compiler.exe",
    "build/Release/arabic_compiler.exe",
    "cmake-build-debug/arabic_compiler.exe",
    "cmake-build-release/arabic_compiler.exe",
]

IR_MARKER = "--- Instructions ---"
OUTPUT_MARKER = "--- Output ---"


@dataclass
class CompilerRunResult:
    ir: str
    output: str
    error: Optional[str]
    used_mock: bool


def find_backend_exe() -> Optional[Path]:
    override = os.environ.get("ARABIC_COMPILER_EXE")
    if override:
        p = Path(override)
        if p.is_file():
            return p

    for rel in CANDIDATE_EXE_PATHS:
        p = PROJECT_ROOT / rel
        if p.is_file():
            return p

    return None


def _parse_stdout(stdout: str, stderr: str) -> CompilerRunResult:
    if IR_MARKER in stdout and OUTPUT_MARKER in stdout:
        _, rest = stdout.split(IR_MARKER, 1)
        ir_part, output_part = rest.split(OUTPUT_MARKER, 1)
        output = output_part.strip("\n")
        if stderr.strip():
            output = (output + "\n\n" if output else "") + stderr.strip()
        return CompilerRunResult(ir=ir_part.strip("\n"), output=output, error=None, used_mock=False)
    return CompilerRunResult(ir="", output="", error=(stderr or stdout).strip(), used_mock=False)


def _mock_result(source: str) -> CompilerRunResult:
    lines = [ln for ln in source.splitlines() if ln.strip()]
    numbered = "\n".join(f"  {i + 1}. {ln}" for i, ln in enumerate(lines)) or "  (no non-blank lines)"
    ir = (
        "[MOCK MODE]\n"
        "No compiled backend found yet (build/arabic_compiler.exe is missing).\n"
        "This panel is a placeholder, not real compiler output - it will switch\n"
        "to the real thing automatically once the project is built.\n\n"
        f"Received {len(lines)} non-blank line(s) from the editor:\n{numbered}"
    )
    output = "[MOCK MODE] No program was actually executed."
    return CompilerRunResult(ir=ir, output=output, error=None, used_mock=True)


def run_program(source: str, timeout: float = 5.0) -> CompilerRunResult:
    exe = find_backend_exe()
    if exe is None:
        return _mock_result(source)

    try:
        proc = subprocess.run(
            [str(exe), "--ir"],
            input=source.encode("utf-8"),
            capture_output=True,
            timeout=timeout,
        )
    except subprocess.TimeoutExpired:
        return CompilerRunResult(ir="", output="", error=f"{exe.name} did not respond within {timeout}s.", used_mock=False)
    except OSError as e:
        return CompilerRunResult(ir="", output="", error=f"Could not run {exe}: {e}", used_mock=False)

    stdout = proc.stdout.decode("utf-8", errors="replace")
    stderr = proc.stderr.decode("utf-8", errors="replace")

    if proc.returncode != 0 and not stdout.strip():
        if stderr.strip():
            message = stderr.strip()
        else:
            message = (
                f"{exe.name} crashed (code {proc.returncode}) before producing any output.\n"
                "This usually means the GUI itself was launched with pythonw.exe (no console) "
                "instead of python.exe/py. Relaunch with: py gui/app.py"
            )
        return CompilerRunResult(ir="", output="", error=message, used_mock=False)

    return _parse_stdout(stdout, stderr)
