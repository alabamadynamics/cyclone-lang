#ifndef STRINGS_H
#define STRINGS_H
#include <stdio.h>
#include <stdlib.h>

typedef char str[];

unsigned int findLen(const str t) {
    unsigned int ptr = 0;
    while (t[ptr] != '\0') { ptr++; }
    return ptr;
}

unsigned int comp(const str t1, const str t2) {
    unsigned int ptr = 0;
    if (findLen(t1) != findLen(t2)) {
        return 1;
    } else {
        while (t1[ptr] != '\0' && t2[ptr] != '\0') {
            if (t1[ptr] != t2[ptr]) {
                return 1;
            } else {
                ptr++;
            }
        }
        return 0;
    }
}

unsigned int findChar(const str t, const char find) {
    unsigned int ptr = 0;
    while (t[ptr] != find) {
        if (t[ptr] == '\0') { printf("In string '%s', character '%c' was not found. Exiting with error code 1.\n", t, find); exit(1); }
        ptr++;
    }
    return ptr;
}

unsigned int ncomp(const str t1, const str t2, const int n) {
    unsigned int ptr = 0;
    if (t1[ptr] != t2[ptr]) { return 1; }
    while (ptr <= n) {
        if (ptr == n) {
            return 0;
        } if (t1[ptr] == t2[ptr]) { ptr++; } else { return 1; }
    }
    if (t1[ptr] != t2[ptr]) { return 1; }
    else { return 0; }
}

#endif
