#pragma once
#include "compiler.h"
#include <vector>

class VM {
    std::vector<int> stk;
    std::vector<int> vars;

    void push(int v);
    int pop();

public:
    void execute(const ProgramCode& prog);
};
