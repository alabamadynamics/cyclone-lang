/*
On this day, December 28th, 2026, Cyclone printed it's first message, that being "Hello World!"

It is not very much, but it still works.
*/
#ifndef CYCLONE_HPP
#define CYCLONE_HPP
#include <iostream>
#include <string>
#include <vector>
#include "lexer.hpp"
#include "cvm.hpp"
#include "codegen.hpp"

void exec(std::string_view s, bool d = false) {
	if (d) {
		DEBUG_LEXER = true;
		DEBUG_CVM = 1;
	}
	std::vector<uint8_t> m = generate(Lexer::lex(s));
	interpret(m, m.size());
}

void repl() {
	std::cout << "( Cyclone REPL v0.1 )\n( Enter a line to get started. )\n\n";
	std::string line = "";
	while (true) {
		std::cout << "> ";
		std::getline(std::cin, line);
		exec(line);
	}
}
#endif