#ifndef ERRNO_H
#define ERRNO_H

#include <stdio.h>
#include <string.h>

void error(const int exit_code=1, const char filename[]="errno.h", const int lineno=1, const int col=1, const char line[]="", const char errtype[]= "SyntaxError", const char err[]= "") {
	
	printf("\033[1m%s\033[0m (using script '%s'):", errtype, filename);
	printf("\n\tLine %d", lineno);
	printf(", column %d:\n\t\t\033[1m%s\033[0m\n\t\t", col, line);
	unsigned int ptr = 0;
	while (ptr <= strlen(line)) {
		if (ptr == (col - 2)) {
			printf("\033[1m ^ \033[0m");
			ptr += 4;
		}
		printf("\033[91m~\033[0m");
		ptr++;
	}
	printf("\n[\033[1mExit Code\033[0m]: %d\n", exit_code);
}
#endif