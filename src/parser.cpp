#include "parser.h"
#include <stdexcept>

Tok& Parser::peek() {
    return toks[pos];
}

Tok Parser::take(TokKind want) {
    if (toks[pos].kind != want) {
        throw std::runtime_error(
            "Line " + std::to_string(toks[pos].line) + ": unexpected token '" + toks[pos].text + "'"
        );
    }
    Tok t = toks[pos];
    pos++;
    return t;
}

std::unique_ptr<ProgNode> Parser::parse() {
    auto prog = std::make_unique<ProgNode>();
    while (peek().kind != TokKind::END_TOK) {
        prog->stmts.push_back(parseStmt());
    }
    return prog;
}

std::vector<NodePtr> Parser::parseBlock() {
    take(TokKind::LBRACE);
    std::vector<NodePtr> list;
    while (peek().kind != TokKind::RBRACE) {
        if (peek().kind == TokKind::END_TOK) {
            throw std::runtime_error("Missing closing '}'");
        }
        list.push_back(parseStmt());
    }
    take(TokKind::RBRACE);
    return list;
}

NodePtr Parser::parseStmt() {
    if (peek().kind == TokKind::KW_LET) {
        take(TokKind::KW_LET);
        std::string name = take(TokKind::IDENT).text;
        if (peek().kind == TokKind::ASSIGN) {
            take(TokKind::ASSIGN);
            auto e = parseExpr();
            take(TokKind::SEMI);
            return std::make_unique<SetNode>(std::move(name), std::move(e));
        }
        take(TokKind::SEMI);
        return std::make_unique<SetNode>(std::move(name), std::make_unique<NumNode>(0));
    }

    if (peek().kind == TokKind::IDENT) {
        std::string name = take(TokKind::IDENT).text;
        take(TokKind::ASSIGN);
        auto e = parseExpr();
        take(TokKind::SEMI);
        return std::make_unique<SetNode>(std::move(name), std::move(e));
    }

    if (peek().kind == TokKind::KW_PRINT) {
        take(TokKind::KW_PRINT);
        take(TokKind::LPAREN);
        NodePtr e;
        if (peek().kind == TokKind::STR) {
            e = std::make_unique<StrNode>(take(TokKind::STR).text);
        } else {
            e = parseExpr();
        }
        take(TokKind::RPAREN);
        take(TokKind::SEMI);
        return std::make_unique<PrintNode>(std::move(e));
    }

    if (peek().kind == TokKind::KW_INPUT) {
        take(TokKind::KW_INPUT);
        take(TokKind::LPAREN);
        std::string name = take(TokKind::IDENT).text;
        take(TokKind::RPAREN);
        take(TokKind::SEMI);
        return std::make_unique<InputNode>(std::move(name));
    }

    if (peek().kind == TokKind::KW_IF) {
        take(TokKind::KW_IF);
        take(TokKind::LPAREN);
        auto cond = parseExpr();
        take(TokKind::RPAREN);
        auto node = std::make_unique<IfNode>();
        node->cond = std::move(cond);
        node->yesBody = parseBlock();
        if (peek().kind == TokKind::KW_ELSE) {
            take(TokKind::KW_ELSE);
            node->noBody = parseBlock();
        }
        return node;
    }

    if (peek().kind == TokKind::KW_WHILE) {
        take(TokKind::KW_WHILE);
        take(TokKind::LPAREN);
        auto cond = parseExpr();
        take(TokKind::RPAREN);
        auto node = std::make_unique<WhileNode>();
        node->cond = std::move(cond);
        node->body = parseBlock();
        return node;
    }

    throw std::runtime_error(
        "Line " + std::to_string(peek().line) + ": invalid statement '" + peek().text + "'"
    );
}

NodePtr Parser::parseExpr() {
    auto left = parseTerm();
    while (
        peek().kind == TokKind::PLUS ||
        peek().kind == TokKind::MINUS ||
        peek().kind == TokKind::EQ_OP ||
        peek().kind == TokKind::LT_OP
    ) {
        std::string op = toks[pos].text;
        pos++;
        auto right = parseTerm();
        left = std::make_unique<OpNode>(std::move(op), std::move(left), std::move(right));
    }
    return left;
}

NodePtr Parser::parseTerm() {
    auto left = parseUnary();
    while (peek().kind == TokKind::STAR || peek().kind == TokKind::SLASH) {
        std::string op = toks[pos].text;
        pos++;
        auto right = parseUnary();
        left = std::make_unique<OpNode>(std::move(op), std::move(left), std::move(right));
    }
    return left;
}

NodePtr Parser::parseUnary() {
    if (peek().kind == TokKind::MINUS) {
        pos++;
        auto sub = parseUnary();
        return std::make_unique<OpNode>("-", std::make_unique<NumNode>(0), std::move(sub));
    }

    if (peek().kind == TokKind::PLUS) {
        pos++;
        return parseUnary();
    }

    if (peek().kind == TokKind::NUM) {
        int val = std::stoi(toks[pos].text);
        pos++;
        return std::make_unique<NumNode>(val);
    }

    if (peek().kind == TokKind::BOOL_T) {
        pos++;
        return std::make_unique<BoolNode>(true);
    }

    if (peek().kind == TokKind::BOOL_F) {
        pos++;
        return std::make_unique<BoolNode>(false);
    }

    if (peek().kind == TokKind::IDENT) {
        std::string name = toks[pos].text;
        pos++;
        return std::make_unique<VarNode>(std::move(name));
    }

    if (peek().kind == TokKind::LPAREN) {
        take(TokKind::LPAREN);
        auto inner = parseExpr();
        take(TokKind::RPAREN);
        return inner;
    }

    throw std::runtime_error(
        "Line " + std::to_string(peek().line) + ": bad token in expression '" + toks[pos].text + "'"
    );
}
