#include "vm.h"
#include <iostream>
#include <stdexcept>

void VM::push(int v) {
    stk.push_back(v);
}

int VM::pop() {
    if (stk.empty()) {
        throw std::runtime_error("Stack underflow");
    }
    int v = stk.back();
    stk.pop_back();
    return v;
}

void VM::execute(const ProgramCode& prog) {
    vars.assign(prog.varNames.size(), 0);
    size_t ip = 0;

    while (ip < prog.insts.size()) {
        const Inst& cur = prog.insts[ip];

        switch (cur.op) {
            case CodeOp::PUSH_I:
                push(cur.val);
                break;

            case CodeOp::PUSH_S:
                push(cur.val);
                break;

            case CodeOp::LOAD_V:
                push(vars[cur.val]);
                break;

            case CodeOp::STORE_V:
                vars[cur.val] = pop();
                break;

            case CodeOp::ADD_I: {
                int b = pop();
                int a = pop();
                push(a + b);
                break;
            }

            case CodeOp::SUB_I: {
                int b = pop();
                int a = pop();
                push(a - b);
                break;
            }

            case CodeOp::MUL_I: {
                int b = pop();
                int a = pop();
                push(a * b);
                break;
            }

            case CodeOp::DIV_I: {
                int b = pop();
                int a = pop();
                if (b == 0) {
                    throw std::runtime_error("Division by zero");
                }
                push(a / b);
                break;
            }

            case CodeOp::EQ_I: {
                int b = pop();
                int a = pop();
                push(a == b ? 1 : 0);
                break;
            }

            case CodeOp::LT_I: {
                int b = pop();
                int a = pop();
                push(a < b ? 1 : 0);
                break;
            }

            case CodeOp::OUT_I:
                std::cout << pop() << "\n";
                break;

            case CodeOp::OUT_S: {
                int idx = pop();
                if (idx >= 0 && idx < static_cast<int>(prog.strPool.size())) {
                    std::cout << prog.strPool[idx] << "\n";
                }
                break;
            }

            case CodeOp::IN_V: {
                int val = 0;
                std::cout << "Enter value: ";
                if (!(std::cin >> val)) {
                    throw std::runtime_error("Invalid integer input");
                }
                vars[cur.val] = val;
                break;
            }

            case CodeOp::JMP:
                ip = static_cast<size_t>(cur.val);
                continue;

            case CodeOp::JMP_Z:
                if (pop() == 0) {
                    ip = static_cast<size_t>(cur.val);
                    continue;
                }
                break;

            case CodeOp::STOP:
                return;
        }

        ip++;
    }
}
