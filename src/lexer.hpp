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
#define tokens std::vector<std::variant<Token, std::string_view>>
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
    tokens lex(std::string_view text) {
        tokens out = {};
        unsigned int ptr = 0;
        std::string __repr__ = "{";
        out.reserve(text.size() / 5);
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
                    std::string_view itemp2 = temp2;
                    out.push_back(STRING_LIT);
                    out.push_back(itemp2);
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
                    std::string_view itemp3 = temp3;
                    out.push_back(STRING_LIT);
                    out.push_back(itemp3);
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
                    std::string_view itemp4 = temp4;
                    out.push_back(STRING_LIT);
                    out.push_back(itemp4);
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
                std::string_view itemp = temp;
                out.push_back(STRING_LIT);
                out.push_back(itemp);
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

/*
// I got Gemini the clanker to write this. Uncomment the below snippet if you want to see the lexer's lines per second, which should be about 310k.'

#include <chrono>

static std::string makeSampleInput(int targetLines) {
    const std::string block =
        "let count = 0\n"
        "let message = \"hello world\"\n"
        "print(message)\n";
    const int blockLines = 3;
    int repeats = (targetLines + blockLines - 1) / blockLines;

    std::string out;
    out.reserve(repeats * block.size());
    for (int i = 0; i < repeats; ++i) {
        out += block;
    }
    return out;
}

int main() {
    DEBUG_LEXER = false;
    const int linesPerRun = 10000;
    const int iterations = 500;
    std::string input = makeSampleInput(linesPerRun);

    volatile size_t sink = 0;

    // Warm up caches
    for (int i = 0; i < 10; ++i) {
        auto t = Lexer::lex(input);
        sink = sink + t.size();
    }

    auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < iterations; ++i) {
        auto t = Lexer::lex(input);
        sink = sink + t.size();
    }
    auto end = std::chrono::steady_clock::now();

    double seconds = std::chrono::duration<double>(end - start).count();
    double totalLines = static_cast<double>(linesPerRun) * iterations;
    double linesPerSec = totalLines / seconds;

    std::cout << "Elapsed: " << seconds << " s\n";
    std::cout << "Lines/sec: " << linesPerSec << "\n";
    std::cout << "Sink: " << sink << "\n";
    return 0;
}
*/