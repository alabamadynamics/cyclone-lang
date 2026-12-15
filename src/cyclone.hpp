#ifndef CYCLONE_HPP
#define CYCLONE_HPP
#include <iostream>
#include <string>
#include "lexer.hpp"
#include "cvm.h"
#include "strings.h"
// #include "codegen.hpp"
namespace cyclone {
	void exec(std::string s) {
		// interpret(generate(lex(s)));
	}
	void repl() {
		std::cout << "( Cyclone REPL v0.1 )\n( Enter a line to get started. )\n\n";
		std::string line = "";
		while (true) {
			std::cout << "> ";
			std::cin >> line;
			exec(line);
		}
	}
}
#endif
