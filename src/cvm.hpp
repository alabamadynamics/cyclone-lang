/*
12-17-26: New rewrite in C++20 because the stack in the C version would not behave.

OPCODES:

push x - Loads x to stack
call - Calls stack[-1] with stack[-2] as the argument
build_var - Creates variable named based on stack[-1] with value of stack[-2]
get_name - Loads variable from table based on stack[-1]
pop x - Pops top of stack x number of times
add/sub/multiply/divide/modulo - Performs according action with top two numbers of stack, then pops those two numbers, and then pushes the result to the stack.
halt - Exits the program with the top of the stack

Ok so here is how a basic program works:

0xf0 72 // Loads 72 to the stack
0xf0 0x00 // Loads 0x00 to the stack
0xf4 1 // Pops the top of the stack one time
0xf1 // Calls the top of the stack
0xf4 0xf4 // Pops the top of the stack twice for future function calls

*/
#ifndef CVM_HPP
#define CVM_HPP
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <stack>
#include <vector>
#include <map>
#include <variant>
#define MEBIBYTE 1024 * 1024
#define debug(x) if (DEBUG_CVM == 1) { std::cout << x; }
#if defined(_WIN32)
		#include <windows.h>
	#else
		#include <unistd.h>
#endif

std::stack<int32_t> stack;
unsigned int sp = 0;
int32_t mem[1] = {};
int DEBUG_CVM = 0;
bool calling = false;
std::stack<std::string_view> pool;
std::map<std::string, std::variant<int, double, std::string>> globals;

void SLEEP(uint32_t s) {
	#if defined(_WIN32)
		Sleep(s * 1000);
	#else
		sleep(s);
	#endif
}

typedef enum : uint8_t {
	PUSH,
	CALL,
	HALT,
	ADD,
	SUBTRACT,
	MULTIPLY,
	DIVIDE,
	MODULO,
	IS_EVEN,
	IS_NEGATIVE,
	POP,
	PRINT,
	PAUSE
} Instruction;

void interpret(std::vector<uint8_t> program, size_t len) {
    unsigned int ptr = 0;
    while (ptr != len) {
        switch (program[ptr]) {
            case PUSH:
                debug("Pushed to stack.\n");
                stack.push((int32_t) program[ptr + 1]);
                ptr += 2;
                continue;
            case CALL:
                debug("Called a function.\n");
                switch (stack.top()) {
                    case 0x00:
                        stack.pop();
                        printf("%c", stack.top());
                        debug("\n");
                        break;
                    case 0x01:
                        stack.pop();
                        printf("%d", stack.top());
                        debug("\n");
                        break;
                    default:
                        debug("Invalid function.\n");
                }
                ptr++;
                continue;
            case HALT:
                debug("Exiting...\n");
                exit(stack.top());
                ptr++;
                continue;
            case ADD: {
                debug("Added.\n");
                int32_t right = stack.top();
                stack.pop();
                int32_t left = stack.top();
                stack.pop();
                stack.push(left + right);
                ptr++;
                continue;
            } case SUBTRACT: {
                debug("Subtracted.\n");
                int32_t right = stack.top();
                stack.pop();
                int32_t left = stack.top();
                stack.pop();
                stack.push(left - right);
                ptr++;
                continue;
            } case MULTIPLY: {
                debug("Multiplied.\n");
                int32_t right = stack.top();
                stack.pop();
                int32_t left = stack.top();
                stack.pop();
                stack.push(left * right);
                ptr++;
                continue;
            } case DIVIDE: {
                debug("Divided.\n");
                int32_t right = stack.top();
                stack.pop();
                int32_t left = stack.top();
                stack.pop();
                stack.push(left / right);
                ptr++;
                continue;
            } case MODULO: {
                debug("Modded.\n");
                int32_t right = stack.top();
                stack.pop();
                int32_t left = stack.top();
                stack.pop();
                stack.push(left % right);
                ptr++;
                continue;
            } case POP: {
                mem[0] = stack.top();
                debug("Popping.\n");
                for (int i = 0; i <= program[ptr + 1]; i++) {
                    stack.pop();
                }
                ptr += 2;
                continue;
            } case IS_EVEN: {
                if (stack.top() % 2 == 0) { stack.push(0); } else { stack.push(1); }
                ptr++;
                continue;
            } case IS_NEGATIVE: {
                if (stack.top() >= 0) { stack.push(0); } else { stack.push(1); }
                ptr++;
                continue;
            } case PRINT: {
            	debug("Printing...\n");
            	std::cout << std::string{pool.top()};
            	ptr++;
            	continue;
            } case PAUSE: {
            	debug("Sleeping.\n");
            	SLEEP(stack.top());
            	ptr++;
            	continue;
            } default:
                ptr++;
                continue;
        }
    }
}

void testCVM() {
    // print(isNegative(4))
    // exit(0)
	std::vector<uint8_t> program{PUSH, 4, IS_NEGATIVE, PUSH, 0x01, CALL, PUSH, 0, HALT};
	interpret(program, sizeof(program) / sizeof(program[0]));
}
#endif