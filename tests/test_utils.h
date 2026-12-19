#pragma once

#include <iostream>
#include <string>

using namespace std;

inline int g_testsRun = 0;
inline int g_testsFailed = 0;

#define CHECK(cond, description)                                               \
    do {                                                                       \
        g_testsRun++;                                                         \
        if (!(cond)) {                                                         \
            g_testsFailed++;                                                   \
            cout << "[FAIL] " << description << "  (" << #cond << ")\n";       \
        } else {                                                               \
            cout << "[ OK ] " << description << "\n";                          \
        }                                                                      \
    } while (0)

#define CHECK_THROWS_MSG(expr, expectedMsg, description)                       \
    do {                                                                       \
        g_testsRun++;                                                         \
        bool threw = false;                                                    \
        string actualMsg;                                                      \
        try {                                                                  \
            expr;                                                              \
        } catch (const CompileError& e) {                                      \
            threw = true;                                                      \
            actualMsg = e.message;                                             \
        }                                                                      \
        if (threw && actualMsg == (expectedMsg)) {                             \
            cout << "[ OK ] " << description << "\n";                          \
        } else {                                                               \
            g_testsFailed++;                                                   \
            cout << "[FAIL] " << description << "  expected=\""                \
                 << (expectedMsg) << "\" actual=\""                           \
                 << (threw ? actualMsg : string("<no throw>"))                \
                 << "\"\n";                                                   \
        }                                                                      \
    } while (0)

inline int TEST_REPORT() {
    cout << "\n" << (g_testsRun - g_testsFailed) << "/" << g_testsRun << " checks passed.\n";
    return g_testsFailed == 0 ? 0 : 1;
}
