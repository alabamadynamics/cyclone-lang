#ifndef CODEGEN_HPP
#define CODEGEN_HPP
#include "errno.h"
#include <vector>
#include <variant>
#include <string>
#include "cvm.hpp"
#include "lexer.hpp"
using enum Instruction;

std::vector<uint8_t> generate(tokens Main) {
	unsigned int i = 0;
	std::vector<uint8_t> list = {};
	while (i < Main.size()) {
		if (Main[i].t == EOF_TOKEN) {
			if (stack.empty()) {
				list.push_back(PUSH);
				list.push_back(0x0);
			}
			list.push_back(HALT);
			i++;
			continue;
		} else if (Main[i].t == IDENTIFIER && Main[i].v == "print") {
			i++;
			if (Main[i].t == LPAREN) {
				i++;
				pool.push(Main[i].v);
				list.push_back(PRINT);
				i++;
			} else {
				error(1, "codegen.hpp", 0, Main[i].pos, "", "SyntaxError", "Expected '(', but it was not found.");
				exit(1);
			}
			continue;
		} else {
			i++;
			continue;
		}
	}
	return list;
}
#endif