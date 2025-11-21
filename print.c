
// printing engine for lisp interpreter
#include <stdio.h>
#include <stdlib.h>
#include "parse.h"
#include "lisp.h"
#include "print.h"

// print a lisp object to stdout
void print_lisp(sexpr *obj)
{
    if (obj->type == T_NIL)
    {
        printf("()");
    }
    else if (obj->type == T_DOUBLE)
    {
        printf("%f", obj->v.d);
    }
    else if (obj->type == T_LONG)
    {
        printf("%ld", obj->v.l);
    }
    else if (obj->type == T_STRING)
    {
        printf("\"%s\"", obj->v.str);
    }
    else if (obj->type == T_SYMBOL)
    {
        printf("%s", obj->v.sym);
    }
    else if (obj->type == T_CONS)
    {
        printf("(");
        sexpr *p = obj;
        int first = 1;
        while (p->type == T_CONS)
        {
            if (!first)
                printf(" ");
            print_lisp(car(p));
            p = cdr(p);
            first = 0;
        }
        if (!is_nil(p))
        {
            printf(" . ");
            print_lisp(p);
        }
        printf(")");
    }
}
