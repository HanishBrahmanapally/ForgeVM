#include "compiler.h"
#include <stdexcept>

int Compiler::findVar(const std::string& name) {
    for (int i = 0; i < static_cast<int>(out.varNames.size()); i++) {
        if (out.varNames[i] == name) return i;
    }
    out.varNames.push_back(name);
    return static_cast<int>(out.varNames.size()) - 1;
}

int Compiler::addStr(const std::string& text) {
    for (int i = 0; i < static_cast<int>(out.strPool.size()); i++) {
        if (out.strPool[i] == text) return i;
    }
    out.strPool.push_back(text);
    return static_cast<int>(out.strPool.size()) - 1;
}

void Compiler::emitBlock(const std::vector<NodePtr>& block) {
    for (size_t i = 0; i < block.size(); i++) {
        emitNode(block[i].get());
    }
}

void Compiler::emitNode(const AstNode* node) {
    if (auto* n = dynamic_cast<const NumNode*>(node)) {
        out.insts.push_back({CodeOp::PUSH_I, n->val});
    } else if (auto* n = dynamic_cast<const StrNode*>(node)) {
        out.insts.push_back({CodeOp::PUSH_S, addStr(n->text)});
    } else if (auto* n = dynamic_cast<const BoolNode*>(node)) {
        out.insts.push_back({CodeOp::PUSH_I, n->val ? 1 : 0});
    } else if (auto* n = dynamic_cast<const VarNode*>(node)) {
        out.insts.push_back({CodeOp::LOAD_V, findVar(n->name)});
    } else if (auto* n = dynamic_cast<const OpNode*>(node)) {
        emitNode(n->left.get());
        emitNode(n->right.get());
        if (n->op == "+")       out.insts.push_back({CodeOp::ADD_I});
        else if (n->op == "-")  out.insts.push_back({CodeOp::SUB_I});
        else if (n->op == "*")  out.insts.push_back({CodeOp::MUL_I});
        else if (n->op == "/")  out.insts.push_back({CodeOp::DIV_I});
        else if (n->op == "==") out.insts.push_back({CodeOp::EQ_I});
        else if (n->op == "<")  out.insts.push_back({CodeOp::LT_I});
        else throw std::runtime_error("Unknown operator '" + n->op + "'");
    } else if (auto* n = dynamic_cast<const SetNode*>(node)) {
        emitNode(n->expr.get());
        out.insts.push_back({CodeOp::STORE_V, findVar(n->name)});
    } else if (auto* n = dynamic_cast<const PrintNode*>(node)) {
        if (dynamic_cast<const StrNode*>(n->expr.get())) {
            emitNode(n->expr.get());
            out.insts.push_back({CodeOp::OUT_S});
        } else {
            emitNode(n->expr.get());
            out.insts.push_back({CodeOp::OUT_I});
        }
    } else if (auto* n = dynamic_cast<const InputNode*>(node)) {
        out.insts.push_back({CodeOp::IN_V, findVar(n->varName)});
    } else if (auto* n = dynamic_cast<const IfNode*>(node)) {
        emitNode(n->cond.get());
        int jmpZPos = static_cast<int>(out.insts.size());
        out.insts.push_back({CodeOp::JMP_Z, 0});

        emitBlock(n->yesBody);

        if (!n->noBody.empty()) {
            int jmpPos = static_cast<int>(out.insts.size());
            out.insts.push_back({CodeOp::JMP, 0});
            out.insts[jmpZPos].val = static_cast<int>(out.insts.size());
            emitBlock(n->noBody);
            out.insts[jmpPos].val = static_cast<int>(out.insts.size());
        } else {
            out.insts[jmpZPos].val = static_cast<int>(out.insts.size());
        }
    } else if (auto* n = dynamic_cast<const WhileNode*>(node)) {
        int topPos = static_cast<int>(out.insts.size());
        emitNode(n->cond.get());
        int jmpZPos = static_cast<int>(out.insts.size());
        out.insts.push_back({CodeOp::JMP_Z, 0});
        emitBlock(n->body);
        out.insts.push_back({CodeOp::JMP, topPos});
        out.insts[jmpZPos].val = static_cast<int>(out.insts.size());
    } else if (auto* n = dynamic_cast<const ProgNode*>(node)) {
        emitBlock(n->stmts);
        out.insts.push_back({CodeOp::STOP});
    }
}

ProgramCode Compiler::compile(const ProgNode* prog) {
    out.insts.clear();
    out.varNames.clear();
    out.strPool.clear();
    emitNode(prog);
    return std::move(out);
}
