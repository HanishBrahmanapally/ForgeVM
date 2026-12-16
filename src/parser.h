#pragma once
#include "lexer.h"
#include <memory>
#include <string>
#include <vector>

struct AstNode {
    virtual ~AstNode() = default;
};
using NodePtr = std::unique_ptr<AstNode>;

struct NumNode : AstNode {
    int val;
    explicit NumNode(int v) : val(v) {}
};

struct StrNode : AstNode {
    std::string text;
    explicit StrNode(std::string s) : text(std::move(s)) {}
};

struct BoolNode : AstNode {
    bool val;
    explicit BoolNode(bool v) : val(v) {}
};

struct VarNode : AstNode {
    std::string name;
    explicit VarNode(std::string n) : name(std::move(n)) {}
};

struct OpNode : AstNode {
    std::string op;
    NodePtr left;
    NodePtr right;
    OpNode(std::string o, NodePtr l, NodePtr r)
        : op(std::move(o)), left(std::move(l)), right(std::move(r)) {}
};

struct SetNode : AstNode {
    std::string name;
    NodePtr expr;
    SetNode(std::string n, NodePtr e)
        : name(std::move(n)), expr(std::move(e)) {}
};

struct PrintNode : AstNode {
    NodePtr expr;
    explicit PrintNode(NodePtr e) : expr(std::move(e)) {}
};

struct InputNode : AstNode {
    std::string varName;
    explicit InputNode(std::string n) : varName(std::move(n)) {}
};

struct IfNode : AstNode {
    NodePtr cond;
    std::vector<NodePtr> yesBody;
    std::vector<NodePtr> noBody;
};

struct WhileNode : AstNode {
    NodePtr cond;
    std::vector<NodePtr> body;
};

struct ProgNode : AstNode {
    std::vector<NodePtr> stmts;
};

class Parser {
    std::vector<Tok> toks;
    size_t pos = 0;

    Tok& peek();
    Tok take(TokKind want);
    NodePtr parseStmt();
    NodePtr parseExpr();
    NodePtr parseTerm();
    NodePtr parseUnary();
    std::vector<NodePtr> parseBlock();

public:
    explicit Parser(std::vector<Tok> t) : toks(std::move(t)) {}
    std::unique_ptr<ProgNode> parse();
};
