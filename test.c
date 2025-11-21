/*
sexpr Interpreter
Daniel Szurek
CS 503

Compile: cc -std=c11 -Wall -Wextra -o test test.c lisp.c parse.c print.c
Run: ./test

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <errno.h>
#include <stdbool.h>
#include "print.h"
#include "parse.h"
#include "lisp.h"

int main()
{
    printf("Beginning Tests...\n\n");

    printf("SPRINT 1: Data Structures\n");

    sexpr *n = make_nil();
    printf("is_nil: ");
    print_lisp(is_nil(n));
    printf(" (expected t)\n");

    sexpr *d = make_double(3.14);
    printf("is_number (double): ");
    print_lisp(is_number(d));
    printf(" (expected t)\n");
    printf("double value: %f (expected 3.140000)\n", d->v.d);

    sexpr *l = make_long(42);
    printf("is_number (long): ");
    print_lisp(is_number(l));
    printf(" (expected t)\n");
    printf("long value: %ld (expected 42)\n", l->v.l);

    sexpr *sym = make_symbol("hello");
    printf("is_symbol: ");
    print_lisp(is_symbol(sym));
    printf(" (expected t)\n");
    printf("symbol value: %s (expected hello)\n", sym->v.str);

    sexpr *str = make_string("world");
    printf("is_string: ");
    print_lisp(is_string(str));
    printf(" (expected t)\n");

    sexpr *cons_cell = cons(l, n);
    printf("is_list (cons): ");
    print_lisp(is_list(cons_cell));
    printf(" (expected t)\n");
    printf("car value (long): %ld (expected 42)\n", car(cons_cell)->v.l);
    printf("cdr value (nil): ");
    print_lisp(is_nil(cdr(cons_cell)));
    printf(" (expected t)\n");
    printf("is_list (nil): ");
    print_lisp(is_list(n));
    printf(" (expected t)\n");

    printf("is_true (non-nil): ");
    print_lisp(is_true(l));
    printf(" (expected t)\n");
    printf("is_true (nil): ");
    print_lisp(is_true(n));
    printf(" (expected ())\n");

    printf("\nSprint 1 tests complete.\n\n");

    printf("SPRINT 2: List Manipulation\n");

    sexpr *list = cons(d, cons(l, cons(sym, n)));
    printf("Constructed list: ");
    print_lisp(list);
    printf(" (expected (3.14 42 hello))\n");
    printf("is_list (complex list): ");
    print_lisp(is_list(list));
    printf(" (expected t)\n");
    printf("car of list (double): %f (expected 3.140000)\n", car(list)->v.d);
    printf("cdr of list is_list: ");
    print_lisp(is_list(cdr(list)));
    printf(" (expected t)\n");
    printf("car of cdr (long): %ld (expected 42)\n", car(cdr(list))->v.l);
    printf("cdr of cdr is_list: ");
    print_lisp(is_list(cdr(cdr(list))));
    printf(" (expected t)\n");
    printf("car of cdr of cdr (symbol): %s (expected hello)\n", car(cdr(cdr(list)))->v.str);
    printf("cdr of cdr of cdr is_nil: ");
    print_lisp(is_nil(cdr(cdr(cdr(list)))));
    printf(" (expected t)\n");
    printf("Sprint 2 tests complete.\n");

    printf("\nAll tests complete. Sprint 3 tests should be done in program runtime\n");
}
