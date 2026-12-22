/*
Welcome to Cyclone!

=== Syntax ===
let x = y
print(x)
int(x)
str(x)
bool(x)
float(x)
*/
#ifndef CYCLONE_LEXER_HPP
#define CYCLONE_LEXER_HPP
#include <iostream>
#include <string>
#include <vector>
#include <variant>
#define tokens std::vector<std::variant<Token, std::string>>
bool DEBUG_LEXER = false;

enum Token {
    LET,
    IDENTIFIER,
    EQUALS,
    LPAREN,
    RPAREN,
    EOF_TOKEN,
    SEMI,
    NEWLINE,
    STRING_LIT
};

namespace Lexer {
    tokens lex(std::string text) {
        tokens out = {};
        unsigned int ptr = 0;
        std::string __repr__ = "{";
        while (ptr < text.size()) {
            switch (text[ptr]) {
                case '=': out.push_back(EQUALS); __repr__ += "EQUALS, "; ptr++; continue;
                case '(': out.push_back(LPAREN); __repr__ += "LPAREN, "; ptr++; continue;
                case ')': out.push_back(RPAREN); __repr__ += "RPAREN, "; ptr++; continue;
                case ';': out.push_back(SEMI); __repr__ += "SEMI, "; ptr++; continue;
                case '\n': out.push_back(NEWLINE); __repr__ += "NEWLINE, "; ptr++; continue;
                case ' ': ptr++; continue;
                case '\t': ptr++; continue;
                case '"': {
                    __repr__ += "STRING_LIT, ";
                    std::string temp2 = "";
                    ptr++;
                    while (text[ptr] != '"') {
                        temp2 += text[ptr];
                        ptr++;
                    }
                    out.push_back(STRING_LIT);
                    out.push_back(temp2);
                    __repr__ += "'" + temp2 + "', ";
                    ptr++;
                    continue;
                } case '\'': {
                    __repr__ += "STRING_LIT, ";
                    std::string temp3 = "";
                    ptr++;
                    while (text[ptr] != '\'') {
                        temp3 += text[ptr];
                        ptr++;
                    }
                    out.push_back(STRING_LIT);
                    out.push_back(temp3);
                    __repr__ += "'" + temp3 + "', ";
                    ptr++;
                    continue;
                } case '`': {
                    __repr__ += "STRING_LIT, ";
                    std::string temp4 = "";
                    ptr++;
                    while (text[ptr] != '`') {
                        temp4 += text[ptr];
                        ptr++;
                    }
                    out.push_back(STRING_LIT);
                    out.push_back(temp4);
                    __repr__ += "'" + temp4 + "', ";
                    ptr++;
                    continue;
                }
            }
            if (text.substr(ptr, 4) == "let ") {
                __repr__ += "LET, ";
                out.push_back(LET);
                ptr += 4;
                continue;
            } else {
                __repr__ += "IDENTIFIER, ";
                std::string temp = "";
                while (text[ptr] != ' ' && text[ptr] != '(' && text[ptr] != ')' && text[ptr] != ';' && text[ptr] != '\n') {
                    temp += text[ptr];
                    ptr++;
                }
                out.push_back(IDENTIFIER);
                out.push_back(temp);
                __repr__ += "'" + temp + "', ";
                continue;
            }
        }
        out.push_back(EOF_TOKEN);
        if (DEBUG_LEXER) {
            std::cout << __repr__ << "EOF}\n";
        }
        return out;
    }
}
void testLexer(std::string script) {
    DEBUG_LEXER = true;
    Lexer::lex(script);
    DEBUG_LEXER = false;
}
#endif