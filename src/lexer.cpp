#include "lexer.h"
#include <cctype>
#include <stdexcept>

std::vector<Tok> lexSrc(const std::string& src) {
    std::vector<Tok> toks;
    int line = 1;

    for (size_t i = 0; i < src.size(); i++) {
        char ch = src[i];

        if (ch == '\n') {
            line++;
            continue;
        }

        if (std::isspace(static_cast<unsigned char>(ch))) {
            continue;
        }

        if (ch == '"') {
            i++;
            std::string strVal;
            bool closed = false;
            while (i < src.size()) {
                if (src[i] == '\\' && i + 1 < src.size()) {
                    char esc = src[i + 1];
                    if (esc == 'n') strVal.push_back('\n');
                    else if (esc == 't') strVal.push_back('\t');
                    else strVal.push_back(esc);
                    i += 2;
                    continue;
                }
                if (src[i] == '"') {
                    closed = true;
                    break;
                }
                if (src[i] == '\n') line++;
                strVal.push_back(src[i]);
                i++;
            }
            if (!closed) {
                throw std::runtime_error("Line " + std::to_string(line) + ": unterminated string literal");
            }
            toks.push_back({TokKind::STR, strVal, line});
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(ch))) {
            std::string num;
            while (i < src.size() && std::isdigit(static_cast<unsigned char>(src[i]))) {
                num.push_back(src[i]);
                i++;
            }
            i--;
            toks.push_back({TokKind::NUM, num, line});
            continue;
        }

        if (std::isalpha(static_cast<unsigned char>(ch)) || ch == '_') {
            std::string word;
            while (i < src.size() && (std::isalnum(static_cast<unsigned char>(src[i])) || src[i] == '_')) {
                word.push_back(src[i]);
                i++;
            }
            i--;

            if (word == "let")        toks.push_back({TokKind::KW_LET, word, line});
            else if (word == "if")    toks.push_back({TokKind::KW_IF, word, line});
            else if (word == "else")  toks.push_back({TokKind::KW_ELSE, word, line});
            else if (word == "while") toks.push_back({TokKind::KW_WHILE, word, line});
            else if (word == "print") toks.push_back({TokKind::KW_PRINT, word, line});
            else if (word == "input") toks.push_back({TokKind::KW_INPUT, word, line});
            else if (word == "true")  toks.push_back({TokKind::BOOL_T, word, line});
            else if (word == "false") toks.push_back({TokKind::BOOL_F, word, line});
            else                      toks.push_back({TokKind::IDENT, word, line});
            continue;
        }

        if (ch == '+') toks.push_back({TokKind::PLUS, "+", line});
        else if (ch == '-') toks.push_back({TokKind::MINUS, "-", line});
        else if (ch == '*') toks.push_back({TokKind::STAR, "*", line});
        else if (ch == '/') toks.push_back({TokKind::SLASH, "/", line});
        else if (ch == '<') toks.push_back({TokKind::LT_OP, "<", line});
        else if (ch == ';') toks.push_back({TokKind::SEMI, ";", line});
        else if (ch == '(') toks.push_back({TokKind::LPAREN, "(", line});
        else if (ch == ')') toks.push_back({TokKind::RPAREN, ")", line});
        else if (ch == '{') toks.push_back({TokKind::LBRACE, "{", line});
        else if (ch == '}') toks.push_back({TokKind::RBRACE, "}", line});
        else if (ch == '=') {
            if (i + 1 < src.size() && src[i + 1] == '=') {
                toks.push_back({TokKind::EQ_OP, "==", line});
                i++;
            } else {
                toks.push_back({TokKind::ASSIGN, "=", line});
            }
        } else {
            throw std::runtime_error(
                "Line " + std::to_string(line) + ": unexpected char '" + std::string(1, ch) + "'"
            );
        }
    }

    toks.push_back({TokKind::END_TOK, "", line});
    return toks;
}
