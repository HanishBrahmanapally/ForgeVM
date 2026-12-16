#pragma once
#include "parser.h"
#include <cstdint>
#include <string>
#include <vector>

enum class CodeOp : uint8_t {
    PUSH_I,
    PUSH_S,
    LOAD_V,
    STORE_V,
    ADD_I,
    SUB_I,
    MUL_I,
    DIV_I,
    EQ_I,
    LT_I,
    OUT_I,
    OUT_S,
    IN_V,
    JMP,
    JMP_Z,
    STOP
};

struct Inst {
    CodeOp op;
    int val = 0;
};

struct ProgramCode {
    std::vector<Inst> insts;
    std::vector<std::string> varNames;
    std::vector<std::string> strPool;
};

class Compiler {
    ProgramCode out;
    int findVar(const std::string& name);
    int addStr(const std::string& text);
    void emitNode(const AstNode* node);
    void emitBlock(const std::vector<NodePtr>& block);

public:
    ProgramCode compile(const ProgNode* prog);
};
