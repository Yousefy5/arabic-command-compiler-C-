#pragma once

#include <string>

using namespace std;

struct CompileError {
    string message;
};

[[noreturn]] inline void throwErr(const string& msg) {
    throw CompileError{msg};
}
