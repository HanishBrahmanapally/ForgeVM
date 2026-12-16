#pragma once
#include <string>
#include <vector>

enum class TokKind {
    NUM,
    STR,
    BOOL_T,
    BOOL_F,
    IDENT,
    KW_LET,
    KW_IF,
    KW_ELSE,
    KW_WHILE,
    KW_PRINT,
    KW_INPUT,
    PLUS,
    MINUS,
    STAR,
    SLASH,
    EQ_OP,
    LT_OP,
    ASSIGN,
    SEMI,
    LPAREN,
    RPAREN,
    LBRACE,
    RBRACE,
    END_TOK
};

struct Tok {
    TokKind kind;
    std::string text;
    int line = 1;
};

std::vector<Tok> lexSrc(const std::string& src);
