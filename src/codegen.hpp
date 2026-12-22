#ifndef CODEGEN_HPP
#define CODEGEN_HPP
#include <vector>
#include "cvm.hpp"
#include "lexer.hpp"
using enum Instruction;
using enum Token;
std::vector<uint8_t> generate(tokens Main) {
	std::vector<uint8_t> list = {};
	unsigned int i = 0;
	while (i <= Main.size()) {
		if (std::get<Token>(Main[i]) == EOF_TOKEN) {
			list.push_back(HALT);
			i++;
			continue;
		}
	}
	return list;
}
#endif
