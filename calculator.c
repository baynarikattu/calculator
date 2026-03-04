/*
    MIT License

    Copyright (c) 2026 baynarikattu

    Permission is hereby granted, free of charge, to any person obtaining a copy
    of this software and associated documentation files (the "Software"), to deal
    in the Software without restriction, including without limitation the rights
    to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
    copies of the Software, and to permit persons to whom the Software is
    furnished to do so, subject to the following conditions:

    The above copyright notice and this permission notice shall be included in all
    copies or substantial portions of the Software.

    THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
    IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
    FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
    AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
    LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
    OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
    SOFTWARE.
*/

#include <assert.h>
#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024
#define STACK_SIZE 1024

const char *progname;

/* Stack */

long long stack[STACK_SIZE];
size_t stack_index = 0;

bool stack_push(long long n) {
    if (stack_index >= STACK_SIZE) return false;

    stack[stack_index++] = n;

    return true;
}

bool stack_pop(long long *out) {
    if (stack_index == 0) return false;

    stack_index--;

    if (out == NULL) return true;
    *out = stack[stack_index];

    return true;
}

bool stack_require(size_t n) {
    if (stack_index < n) {
        fprintf(stderr, "%s: stack empty\n", progname);
        return false;
    }
    return true;
}

bool stack_pop1(long long *a) {
    if (!stack_require(1)) return false;
    stack_pop(a);
    return true;
}

bool stack_pop2(long long *a, long long *b) {
    if (!stack_require(2)) return false;
    stack_pop(b);
    stack_pop(a);
    return true;
}

/* Operators */

typedef enum {
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV,
    OP_POW,
    OP_SQRT,

    OP_DRP,
    OP_DUP,
    OP_PRNT,
    OP_PRNTSTCK,

    OP_COUNT,
} OpCode;


char op2char(OpCode op) {
    static_assert(OP_COUNT == 10, "update me");
    static const char map[OP_COUNT] = {'+', '-', '*', '/', '^', 'v', '.', 'd', 'p', 'f'};

    assert(op < OP_COUNT);

    return map[op];
}

bool parse_number(const char **buf, long long *out) {
    assert(buf && out);

    char *endptr;
    *out = strtoll(*buf, &endptr, 10);
    if (endptr == *buf) return false;

    *buf = endptr;
    return true;
}

bool parse_op(const char **buf, OpCode *out) {
    assert(buf && out);

    switch (**buf) {
    case '+': *out = OP_ADD;      break;
    case '-': *out = OP_SUB;      break;
    case '*': *out = OP_MUL;      break;
    case '/': *out = OP_DIV;      break;
    case '^': *out = OP_POW;      break;
    case 'v': *out = OP_SQRT;     break;

    case '.': *out = OP_DRP;      break;
    case 'd': *out = OP_DUP;      break;
    case 'p': *out = OP_PRNT;     break;
    case 'f': *out = OP_PRNTSTCK; break;
    default: {
        return false;
    }
    }

    (*buf)++;
    return true;
}

const char *trim_left(const char *string) {
    while (string && isspace(*string)) string++;
    return string;
}

long long powi(long long a, long long b) {
    long long result = 1;
    for (long long i = 0; i < b; i++) {
        result *= a;
    }
    return result;
}

void execute_op(OpCode op) {
    long long a, b;
    switch (op) {
        case OP_ADD: {
            if (stack_pop2(&a, &b)) stack_push(a + b);
        } break;
        case OP_SUB: {
            if (stack_pop2(&a, &b)) stack_push(a - b);
        } break;
        case OP_MUL: {
            if (stack_pop2(&a, &b)) stack_push(a * b);
        } break;
        case OP_DIV: {
            if (stack_pop2(&a, &b)) break;
            if (b != 0) {
                stack_push(a / b);
            } else {
                stack_push(a);
                stack_push(b);
                fprintf(stderr, "%s: divide by zero\n", progname);
                break;
            }
        } break;
        case OP_POW: {
            if (stack_pop2(&a, &b)) stack_push(powi(a, b));
        } break;
        case OP_SQRT: {
            if (stack_pop1(&a)) stack_push(sqrtl(a));
        } break;

        case OP_DRP: {
            stack_pop1(&a);
        } break;
        case OP_DUP: {
            if (!stack_pop1(&a)) break;
            stack_push(a);
            stack_push(a);
        } break;
        case OP_PRNT: {
            if (stack_pop1(&a)) {
                stack_push(a);
                printf("%lld\n", a);
            }
        } break;
        case OP_PRNTSTCK: {
            for (size_t i = 0; i < stack_index; i++) {
                printf("%lld\n", stack[stack_index - i - 1]);
            }
        } break;
        case OP_COUNT: break;
    }
}

int main(int argc, char *argv[]) {
    progname = argv[0];
    char buffer[BUFFER_SIZE];

    OpCode op;
    long long n;

    while (1) {
        if (!fgets(buffer, BUFFER_SIZE, stdin)) return -1;
        const char *buf = buffer;
        while (*buf) {
            buf = trim_left(buf);
            if (!*buf) break;

            if (parse_number(&buf, &n)) {
                stack_push(n);
            } else if (parse_op(&buf, &op)){
                execute_op(op);
            } else {
                break;
            }
        }
    }

    return 0;
}
