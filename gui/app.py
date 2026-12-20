from __future__ import annotations

import tkinter as tk
from tkinter import messagebox, ttk

import compiler_backend as backend

FONT = ("Tahoma", 11)

SAMPLE_PROGRAM = """عرف س
س = 10
عرف ص
ص = 5
اجمع س ص
اطبع س
انتهى"""


class App(tk.Tk):
    def __init__(self):
        super().__init__()
        self.title("Arabic Command Compiler")
        self.geometry("1000x650")
        self._build_widgets()

    def _build_widgets(self):
        toolbar = ttk.Frame(self, padding=6)
        toolbar.pack(side="top", fill="x")

        ttk.Button(toolbar, text="Run ▶", command=self.on_run).pack(side="left")
        ttk.Button(toolbar, text="Load Sample", command=self.on_load_sample).pack(side="left", padx=(6, 0))
        ttk.Button(toolbar, text="Clear", command=self.on_clear).pack(side="left", padx=(6, 0))

        body = ttk.PanedWindow(self, orient="horizontal")
        body.pack(fill="both", expand=True, padx=6, pady=(0, 6))

        left = ttk.Frame(body)
        ttk.Label(left, text="Arabic Source Program").pack(anchor="w")
        self.source_text = tk.Text(left, font=FONT, wrap="word", undo=True)
        self.source_text.pack(fill="both", expand=True)
        body.add(left, weight=1)

        right = ttk.PanedWindow(body, orient="vertical")
        body.add(right, weight=1)

        ir_frame = ttk.Frame(right)
        ttk.Label(ir_frame, text="Intermediate Code (IR)").pack(anchor="w")
        self.ir_text = tk.Text(ir_frame, font=FONT, wrap="word", state="disabled", background="#f4f4f4")
        self.ir_text.pack(fill="both", expand=True)
        right.add(ir_frame, weight=1)

        out_frame = ttk.Frame(right)
        ttk.Label(out_frame, text="Execution Output / Errors").pack(anchor="w")
        self.output_text = tk.Text(out_frame, font=FONT, wrap="word", state="disabled", background="#f4f4f4")
        self.output_text.pack(fill="both", expand=True)
        right.add(out_frame, weight=1)

    def _set_panel(self, widget: tk.Text, text: str, is_error: bool = False):
        widget.configure(state="normal")
        widget.delete("1.0", "end")
        widget.insert("1.0", text)
        widget.configure(state="disabled", foreground=("#a40000" if is_error else "#000000"))

    def on_run(self):
        source = self.source_text.get("1.0", "end-1c")
        if not source.strip():
            messagebox.showinfo("Arabic Command Compiler", "Type a program first.")
            return

        result = backend.run_program(source)

        if result.error:
            self._set_panel(self.ir_text, "")
            self._set_panel(self.output_text, result.error, is_error=True)
        else:
            self._set_panel(self.ir_text, result.ir)
            self._set_panel(self.output_text, result.output)

    def on_load_sample(self):
        self.source_text.delete("1.0", "end")
        self.source_text.insert("1.0", SAMPLE_PROGRAM)

    def on_clear(self):
        self.source_text.delete("1.0", "end")
        self._set_panel(self.ir_text, "")
        self._set_panel(self.output_text, "")


def main():
    App().mainloop()


if __name__ == "__main__":
    main()
