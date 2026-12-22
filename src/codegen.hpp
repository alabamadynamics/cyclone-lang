#ifndef CODEGEN_HPP
#define CODEGEN_HPP
#include <vector>
#include <variant>
#include "cvm.hpp"
#include "lexer.hpp"
using enum Instruction;
using enum Token;
std::vector<uint8_t> generate(tokens Main) {
	std::vector<uint8_t> list = {};
	unsigned int i = 0;
	while (i < Main.size()) {
		if (auto tok = std::get_if<Token>(&Main[i]); tok 
		&& *tok == EOF_TOKEN) {
			if (stack.empty()) {
				list.push_back(PUSH);
				list.push_back(0x00);
				list.push_back(HALT);
			} else {
				list.push_back(HALT);
			}
			i++;
			continue;
		} else {
			i++;
			continue;
		}
	}
	return list;
}
#endif