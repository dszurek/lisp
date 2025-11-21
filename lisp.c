// main lisp functions and setup for list interpreter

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

/*
-------CONSTRUCTION LOGIC--------
*/

sexpr *make_nil(void)
{
    sexpr *l = malloc(sizeof(sexpr));
    if (!l)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    l->type = T_NIL;
    return l;
}

sexpr *make_double(double x)
{
    sexpr *l = malloc(sizeof(sexpr));
    if (!l)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    l->type = T_DOUBLE;
    l->v.d = x;
    return l;
}

sexpr *make_long(long x)
{
    sexpr *l = malloc(sizeof(sexpr));
    if (!l)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    l->type = T_LONG;
    l->v.l = x;
    return l;
}

sexpr *make_string(const char *s)
{
    sexpr *l = malloc(sizeof(sexpr));
    if (!l)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    l->type = T_STRING;
    l->v.str = strdup(s);
    if (!l->v.str)
    {
        perror("strdup");
        exit(EXIT_FAILURE);
    }
    return l;
}

sexpr *make_symbol(const char *s)
{
    sexpr *l = malloc(sizeof(sexpr));
    if (!l)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    l->type = T_SYMBOL;
    l->v.sym = strdup(s);
    if (!l->v.sym)
    {
        perror("strdup");
        exit(EXIT_FAILURE);
    }
    return l;
}

// sprint 2
sexpr *cons(sexpr *car, sexpr *cdr)
{
    sexpr *l = malloc(sizeof(sexpr));
    if (!l)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    l->type = T_CONS;
    l->v.cons.car = car;
    l->v.cons.cdr = cdr;
    return l;
}

sexpr *car(sexpr *p)
{
    if (p->type != T_CONS)
    {
        fprintf(stderr, "ERROR: car called on non-cons\n");
        return NULL;
    }
    return p->v.cons.car;
}

sexpr *cdr(sexpr *p)
{
    if (p->type != T_CONS)
    {
        fprintf(stderr, "ERROR: cdr called on non-cons\n");
        return NULL;
    }
    return p->v.cons.cdr;
}

/*
----------------------------------
------FUNCTIONS & EVALUATION------
----------------------------------
*/

/*
-------ARITHMETIC----------
*/
sexpr *add(sexpr *args, Env *env)
{
    double sum = 0.0;
    while (args->type == T_CONS)
    {
        sexpr *arg = evaluate(car(args), env);
        if (!arg)
        {
            return NULL;
        }
        if (arg->type == T_LONG)
        {
            sum += arg->v.l;
        }
        else if (arg->type == T_DOUBLE)
        {
            sum += arg->v.d;
        }
        else
        {
            fprintf(stderr, "ERROR: add only supports numbers\n");
            return NULL;
        }
        args = cdr(args);
    }
    return make_double(sum);
}

sexpr *subtract(sexpr *args, Env *env)
{
    double diff = 0.0;
    sexpr *first_arg = evaluate(car(args), env);
    if (!first_arg)
    {
        return NULL;
    }
    if (first_arg->type == T_LONG)
    {
        diff = first_arg->v.l;
    }
    else if (first_arg->type == T_DOUBLE)
    {
        diff = first_arg->v.d;
    }
    args = cdr(args);
    while (args->type == T_CONS)
    {
        sexpr *arg = evaluate(car(args), env);
        if (!arg)
        {
            return NULL;
        }
        if (arg->type == T_LONG)
        {
            diff -= arg->v.l;
        }
        else if (arg->type == T_DOUBLE)
        {
            diff -= arg->v.d;
        }
        else
        {
            fprintf(stderr, "ERROR: sub only supports numbers");
            return NULL;
            ;
        }
        args = cdr(args);
    }
    return make_double(diff);
}

sexpr *multiply(sexpr *args, Env *env)
{
    double product = 1.0;
    while (args->type == T_CONS)
    {
        sexpr *arg = evaluate(car(args), env);
        if (!arg)
        {
            return NULL;
        }
        if (arg->type == T_DOUBLE)
        {
            product *= arg->v.d;
        }
        else if (arg->type == T_LONG)
        {
            product *= arg->v.l;
        }
        else
        {
            fprintf(stderr, "ERROR: mul only supports numbers");
            return NULL;
            ;
        }
        args = cdr(args);
    }
    return make_double(product);
}
sexpr *divide(sexpr *args, Env *env)
{
    double quo = 0.0;
    sexpr *first_arg = evaluate(car(args), env);
    if (!first_arg)
    {
        return NULL;
    }
    if (first_arg->type == T_LONG)
    {
        quo = first_arg->v.l;
    }
    else if (first_arg->type == T_DOUBLE)
    {
        quo = first_arg->v.d;
    }
    args = cdr(args);
    while (args->type == T_CONS)
    {
        sexpr *arg = evaluate(car(args), env);
        if (!arg)
        {
            return NULL;
        }
        if (arg->type == T_LONG)
        {
            if (arg->v.l == 0)
            {
                fprintf(stderr, "ERROR: DivisionByZero: cannot divide by zero\n");
                return NULL;
                ;
            }
            else
            {
                quo /= arg->v.l;
            }
        }
        else if (arg->type == T_DOUBLE)
        {
            if (arg->v.d == 0)
            {
                fprintf(stderr, "ERROR: DivisionByZero: cannot divide by zero\n");
                return NULL;
                ;
            }
            else
            {
                quo /= arg->v.d;
            }
        }
        else
        {
            fprintf(stderr, "ERROR: div only supports numbers");
            return NULL;
            ;
        }
        args = cdr(args);
    }
    return make_double(quo);
}
sexpr *modulus(sexpr *args, Env *env)
{
    double mod = 0.0;
    sexpr *first_arg = evaluate(car(args), env);
    if (!first_arg)
    {
        return NULL;
    }
    if (first_arg->type == T_LONG)
    {
        mod = first_arg->v.l;
    }
    else if (first_arg->type == T_DOUBLE)
    {
        mod = first_arg->v.d;
    }
    args = cdr(args);
    while (args->type == T_CONS)
    {
        sexpr *arg = evaluate(car(args), env);
        if (!arg)
        {
            return NULL;
        }
        if (arg->type == T_LONG)
        {
            if (arg->v.l == 0)
            {
                fprintf(stderr, "ERROR: DivisionByZero: cannot mod by zero\n");
                return NULL;
                ;
            }
            else
            {
                mod = fmod(mod, arg->v.l);
            }
        }
        else if (arg->type == T_DOUBLE)
        {
            if (arg->v.d == 0)
            {
                fprintf(stderr, "ERROR: DivisionByZero: cannot mod by zero\n");
                return NULL;
                ;
            }
            else
            {
                mod = fmod(mod, arg->v.d);
            }
        }
        else
        {
            fprintf(stderr, "ERROR: mod only supports numbers");
            return NULL;
            ;
        }
        args = cdr(args);
    }
    return make_double(mod);
}

/*
-------LOGICAL OPERATIONS--------
*/
sexpr *less_than(sexpr *args, Env *env)
{
    if (args->type != T_CONS || cdr(args)->type != T_CONS || cdr(cdr(args))->type != T_NIL)
    {
        fprintf(stderr, "ERROR: lt requires exactly two arguments");
        return NULL;
        ;
    }
    sexpr *arg1 = evaluate(car(args), env);
    if (!arg1)
    {
        return NULL;
    }
    sexpr *arg2 = evaluate(car(cdr(args)), env);
    if (!arg2)
    {
        return NULL;
    }
    if (!is_number(arg1) || !is_number(arg2))
    {
        fprintf(stderr, "ERROR: lt only supports numbers");
        return NULL;
        ;
    }
    bool result;
    if (arg1->type == T_DOUBLE || arg2->type == T_DOUBLE)
    {
        double val1 = (arg1->type == T_DOUBLE) ? arg1->v.d : (double)arg1->v.l;
        double val2 = (arg2->type == T_DOUBLE) ? arg2->v.d : (double)arg2->v.l;
        result = val1 < val2;
    }
    else
    {
        result = arg1->v.l < arg2->v.l;
    }
    return result ? make_symbol("t") : make_nil();
}
sexpr *greater_than(sexpr *args, Env *env)
{
    if (args->type != T_CONS || cdr(args)->type != T_CONS || cdr(cdr(args))->type != T_NIL)
    {
        fprintf(stderr, "ERROR: gt requires exactly two arguments");
        return NULL;
        ;
    }
    sexpr *arg1 = evaluate(car(args), env);
    if (!arg1)
    {
        return NULL;
    }
    sexpr *arg2 = evaluate(car(cdr(args)), env);
    if (!arg2)
    {
        return NULL;
    }

    if (!is_number(arg1) || !is_number(arg2))
    {
        fprintf(stderr, "ERROR: gt only supports numbers");
        return NULL;
        ;
    }
    bool result;
    if (arg1->type == T_DOUBLE || arg2->type == T_DOUBLE)
    {
        double val1 = (arg1->type == T_DOUBLE) ? arg1->v.d : (double)arg1->v.l;
        double val2 = (arg2->type == T_DOUBLE) ? arg2->v.d : (double)arg2->v.l;
        result = val1 > val2;
    }
    else
    {
        result = arg1->v.l > arg2->v.l;
    }

    return result ? make_symbol("t") : make_nil();
}
sexpr *less_than_equal(sexpr *args, Env *env)
{
    if (args->type != T_CONS || cdr(args)->type != T_CONS || cdr(cdr(args))->type != T_NIL)
    {
        fprintf(stderr, "ERROR: lte requires exactly two arguments");
        return NULL;
        ;
    }
    sexpr *arg1 = evaluate(car(args), env);
    if (!arg1)
    {
        return NULL;
    }
    sexpr *arg2 = evaluate(car(cdr(args)), env);
    if (!arg2)
    {
        return NULL;
    }
    if (!is_number(arg1) || !is_number(arg2))
    {
        fprintf(stderr, "ERROR: lte only supports numbers");
        return NULL;
        ;
    }
    bool result;
    if (arg1->type == T_DOUBLE || arg2->type == T_DOUBLE)
    {
        double val1 = (arg1->type == T_DOUBLE) ? arg1->v.d : (double)arg1->v.l;
        double val2 = (arg2->type == T_DOUBLE) ? arg2->v.d : (double)arg2->v.l;
        result = val1 <= val2;
    }
    else
    {
        result = arg1->v.l <= arg2->v.l;
    }
    return result ? make_symbol("t") : make_nil();
}
sexpr *greater_than_equal(sexpr *args, Env *env)
{
    if (args->type != T_CONS || cdr(args)->type != T_CONS || cdr(cdr(args))->type != T_NIL)
    {
        fprintf(stderr, "ERROR: gte requires exactly two arguments");
        return NULL;
        ;
    }
    sexpr *arg1 = evaluate(car(args), env);
    if (!arg1)
    {
        return NULL;
    }
    sexpr *arg2 = evaluate(car(cdr(args)), env);
    if (!arg2)
    {
        return NULL;
    }
    if (!is_number(arg1) || !is_number(arg2))
    {
        fprintf(stderr, "ERROR: gte only supports numbers");
        return NULL;
        ;
    }
    bool result;
    if (arg1->type == T_DOUBLE || arg2->type == T_DOUBLE)
    {
        double val1 = (arg1->type == T_DOUBLE) ? arg1->v.d : (double)arg1->v.l;
        double val2 = (arg2->type == T_DOUBLE) ? arg2->v.d : (double)arg2->v.l;
        result = val1 >= val2;
    }
    else
    {
        result = arg1->v.l >= arg2->v.l;
    }

    return result ? make_symbol("t") : make_nil();
}
sexpr *equal(sexpr *args, Env *env)
{
    if (args->type != T_CONS || cdr(args)->type != T_CONS || cdr(cdr(args))->type != T_NIL)
    {
        fprintf(stderr, "ERROR: eq requires exactly two arguments");
        return NULL;
        ;
    }
    sexpr *arg1 = evaluate(car(args), env);
    if (!arg1)
    {
        return NULL;
    }
    sexpr *arg2 = evaluate(car(cdr(args)), env);
    if (!arg2)
    {
        return NULL;
    }
    if (!is_number(arg1) || !is_number(arg2))
    {
        fprintf(stderr, "ERROR: eq only supports numbers");
        return NULL;
        ;
    }
    bool result;
    if (arg1->type == T_DOUBLE || arg2->type == T_DOUBLE)
    {
        double val1 = (arg1->type == T_DOUBLE) ? arg1->v.d : (double)arg1->v.l;
        double val2 = (arg2->type == T_DOUBLE) ? arg2->v.d : (double)arg2->v.l;
        result = val1 == val2;
    }
    else
    {
        result = arg1->v.l == arg2->v.l;
    }

    return result ? make_symbol("t") : make_nil();
}
sexpr *not_equal(sexpr *args, Env *env)
{
    if (args->type != T_CONS || cdr(args)->type != T_CONS || cdr(cdr(args))->type != T_NIL)
    {
        fprintf(stderr, "ERROR: not requires exactly two arguments");
        return NULL;
    }
    sexpr *arg1 = evaluate(car(args), env);
    if (!arg1)
    {
        return NULL;
    }
    sexpr *arg2 = evaluate(car(cdr(args)), env);
    if (!arg2)
    {
        return NULL;
    }
    if (!is_number(arg1) || !is_number(arg2))
    {
        fprintf(stderr, "ERROR: not only supports numbers");
        return NULL;
    }
    bool result;
    if (arg1->type == T_DOUBLE || arg2->type == T_DOUBLE)
    {
        double val1 = (arg1->type == T_DOUBLE) ? arg1->v.d : (double)arg1->v.l;
        double val2 = (arg2->type == T_DOUBLE) ? arg2->v.d : (double)arg2->v.l;
        result = val1 != val2;
    }
    else
    {
        result = arg1->v.l != arg2->v.l;
    }

    return result ? make_symbol("t") : make_nil();
}

// structural equality for any sexpr
static bool sexpr_equal(sexpr *a, sexpr *b)
{
    if (a == NULL || b == NULL)
        return false;
    if (a->type != b->type)
    {
        // allow numeric comparison across long/double
        if ((a->type == T_LONG || a->type == T_DOUBLE) && (b->type == T_LONG || b->type == T_DOUBLE))
        {
            double va = (a->type == T_DOUBLE) ? a->v.d : (double)a->v.l;
            double vb = (b->type == T_DOUBLE) ? b->v.d : (double)b->v.l;
            return fabs(va - vb) < 1e-9;
        }
        return false;
    }
    switch (a->type)
    {
    case T_NIL:
        return true;
    case T_LONG:
        return a->v.l == b->v.l;
    case T_DOUBLE:
        return fabs(a->v.d - b->v.d) < 1e-9;
    case T_STRING:
        return strcmp(a->v.str, b->v.str) == 0;
    case T_SYMBOL:
        return strcmp(a->v.sym, b->v.sym) == 0;
    case T_CONS:
    {
        sexpr *ac = a;
        sexpr *bc = b;
        while (ac->type == T_CONS && bc->type == T_CONS)
        {
            if (!sexpr_equal(ac->v.cons.car, bc->v.cons.car))
                return false;
            ac = ac->v.cons.cdr;
            bc = bc->v.cons.cdr;
        }
        if (ac->type == T_NIL && bc->type == T_NIL)
            return true;
        return sexpr_equal(ac, bc);
    }
    case T_FUNCTION:
        // functions: compare pointers (identity)
        return a->v.func.name == b->v.func.name && a->v.func.params == b->v.func.params && a->v.func.body == b->v.func.body;
    default:
        return false;
    }
}

sexpr *equal_any(sexpr *args, Env *env)
{
    if (!args || args->type != T_CONS || cdr(args)->type != T_CONS || cdr(cdr(args))->type != T_NIL)
    {
        fprintf(stderr, "ERROR: equal? requires exactly two arguments\n");
        return NULL;
    }
    sexpr *a = evaluate(car(args), env);
    if (!a)
        return NULL;
    sexpr *b = evaluate(car(cdr(args)), env);
    if (!b)
        return NULL;
    return sexpr_equal(a, b) ? make_symbol("t") : make_nil();
}

//-------LOGICAL OPERATIONS--------

sexpr *and(sexpr *args, Env *env)
{
    if (args->type != T_CONS || cdr(args)->type != T_CONS || cdr(cdr(args))->type != T_NIL)
    {
        fprintf(stderr, "ERROR: and requires exactly two arguments");
        return NULL;
    }
    sexpr *arg1 = evaluate(car(args), env);
    if (!arg1)
    {
        return NULL;
    }
    if (is_nil(arg1))
    {
        return make_nil();
    }
    sexpr *arg2 = evaluate(car(cdr(args)), env);
    if (!arg2)
    {
        return NULL;
    }
    if (is_nil(arg2))
    {
        return make_nil();
    }
    return make_symbol("t");
}

sexpr *or(sexpr *args, Env *env)
{
    if (args->type != T_CONS || cdr(args)->type != T_CONS || cdr(cdr(args))->type != T_NIL)
    {
        fprintf(stderr, "ERROR: or requires exactly two arguments");
        return NULL;
    }
    sexpr *arg1 = evaluate(car(args), env);
    if (!arg1)
    {
        return NULL;
    }
    if (is_true(arg1))
    {
        return make_symbol("t");
    }
    sexpr *arg2 = evaluate(car(cdr(args)), env);
    if (!arg2)
    {
        return NULL;
    }
    if (is_true(arg2))
    {
        return make_symbol("t");
    }
    return make_nil();
}

sexpr *if_lisp(sexpr *args, Env *env)
{
    if (args->type != T_CONS || cdr(args)->type != T_CONS || cdr(cdr(args))->type != T_CONS || cdr(cdr(cdr(args)))->type != T_NIL)
    {
        fprintf(stderr, "ERROR: if requires exactly three arguments");
        return NULL;
    }
    sexpr *cond = evaluate(car(args), env);
    if (!cond)
    {
        return NULL;
    }
    if (is_true(cond))
    {
        return evaluate(car(cdr(args)), env);
    }
    else
    {
        return evaluate(car(cdr(cdr(args))), env);
    }
}

sexpr *cond(sexpr *args, Env *env)
{
    while (args->type == T_CONS)
    {
        sexpr *test_expr = car(args);
        sexpr *rest = cdr(args);
        if (!rest || rest->type != T_CONS)
        {
            fprintf(stderr, "ERROR: cond requires pairs of test and result expressions\n");
            return NULL;
        }
        sexpr *result_expr = car(rest);
        sexpr *test = evaluate(test_expr, env);
        if (!test)
            return NULL;
        if (is_true(test))
        {
            return evaluate(result_expr, env);
        }
        // advance by two elements (test and result)
        args = cdr(rest);
    }
    return make_nil(); // no clauses matched
}

/*
-------TYPE CHECKERS--------
*/
bool is_nil(sexpr *p)
{
    return p->type == T_NIL ? true : false;
}

bool is_symbol(sexpr *p)
{
    return p->type == T_SYMBOL ? true : false;
}

bool is_number(sexpr *p)
{
    return p->type == T_LONG || p->type == T_DOUBLE ? true : false;
}

bool is_string(sexpr *p)
{
    return p->type == T_STRING ? true : false;
}

bool is_list(sexpr *p)
{
    return p->type == T_CONS || is_nil(p) ? true : false;
}

bool sexp_to_bool(sexpr *p)
{
    if (is_nil(p))
    {
        return false;
    }
    else
    {
        return true;
    }
}

bool is_true(sexpr *p)
{
    return !is_nil(p) ? true : false;
}

/*
-------ENVIRONMENT & EVALUATION--------
*/
Env *env_create_child(Env *parent)
{
    Env *child = malloc(sizeof(Env));
    if (!child)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    child->symbols = make_nil();
    child->values = make_nil();
    child->parent = parent;
    return child;
}

sexpr *env_lookup(Env *env, const char *name)
{
    sexpr *sym_list = env->symbols;
    sexpr *val_list = env->values;

    while (sym_list && val_list && sym_list->type == T_CONS && val_list->type == T_CONS)
    {
        sexpr *sym = car(sym_list);
        if (strcmp(sym->v.sym, name) == 0)
        {
            return car(val_list);
        }
        sym_list = cdr(sym_list);
        val_list = cdr(val_list);
    }
    if (env->parent)
    {
        return env_lookup(env->parent, name); // if in a nested environment, check parent
    }
    return NULL; // not found
}

/*
--------- DEFINITIONS AND FUNCTIONS ---------
*/
void set(Env *env, sexpr *symbol, sexpr *value)
{
    // If symbol exists in this env, update its corresponding value cell
    sexpr *sym_list = env->symbols;
    sexpr *val_list = env->values;
    while (sym_list && val_list && sym_list->type == T_CONS && val_list->type == T_CONS)
    {
        sexpr *sym = car(sym_list);
        if (strcmp(sym->v.sym, symbol->v.sym) == 0)
        {
            // update the stored value
            val_list->v.cons.car = value;
            return;
        }
        sym_list = cdr(sym_list);
        val_list = cdr(val_list);
    }
    // Not found in this env: if parent exists, recurse up so we update nearest binding
    if (env->parent)
    {
        set(env->parent, symbol, value);
        return;
    }
    // Not found in any parent: create a new binding in this env
    env->symbols = cons(make_symbol(symbol->v.sym), env->symbols);
    env->values = cons(value, env->values);
}

void define(Env *env, sexpr *symbol, sexpr *params, sexpr *body)
{
    // create function object and bind to name
    sexpr *func_symbol = make_symbol(symbol->v.sym);
    sexpr *func = make_function(env, func_symbol, params, body);
    set(env, func_symbol, func);
}

// function definition
sexpr *make_function(Env *env, sexpr *name, sexpr *params, sexpr *body)
{
    sexpr *l = malloc(sizeof(sexpr));
    if (!l)
    {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    l->type = T_FUNCTION;
    l->v.func.name = name;
    l->v.func.params = params;
    l->v.func.body = body;
    l->v.func.env = env;
    return l;
}

sexpr *lambda(Env *env, sexpr *params, sexpr *body)
{
    // Create a new cons cell to hold the lambda definition
    return make_function(env, make_symbol("lambda"), params, body);
}

static sexpr *ensure_list(sexpr *x)
{
    if (!x)
        return make_nil();
    if (x->type == T_CONS || x->type == T_NIL)
        return x;
    return cons(x, make_nil());
}

static sexpr *apply_function(sexpr *fn, sexpr *args, Env *env)
{
    if (!fn || fn->type != T_FUNCTION)
    {
        fprintf(stderr, "ERROR: attempt to call non-function value\n");
        return NULL;
    }

    Env *call_env = env_create_child(fn->v.func.env);
    sexpr *params = fn->v.func.params;
    /* normalize args so a bare value becomes (value) */
    sexpr *arg_iter = ensure_list(args);

    /* Evaluate all argument expressions first into eval_args (preserve order) */
    sexpr *eval_args_head = NULL;
    sexpr *eval_args_tail = NULL;
    {
        sexpr *a = arg_iter;
        while (a->type == T_CONS)
        {
            sexpr *v = evaluate(car(a), env);
            if (!v)
                return NULL;
            if (!eval_args_head)
            {
                eval_args_head = cons(v, make_nil());
                eval_args_tail = eval_args_head;
            }
            else
            {
                eval_args_tail->v.cons.cdr = cons(v, make_nil());
                eval_args_tail = eval_args_tail->v.cons.cdr;
            }
            a = cdr(a);
        }
        if (!eval_args_head)
            eval_args_head = make_nil();
    }

    // Case A: params is a proper list of symbols
    if (params->type == T_CONS)
    {
        sexpr *p = params;
        sexpr *a = eval_args_head;
        while (p->type == T_CONS)
        {
            if (a->type != T_CONS)
            {
                fprintf(stderr, "ERROR: too few arguments supplied\n");
                return NULL;
            }
            sexpr *param_sym = car(p);
            if (!param_sym || param_sym->type != T_SYMBOL)
            {
                fprintf(stderr, "ERROR: invalid parameter list (expected symbols)\n");
                return NULL;
            }
            /* create local binding in call_env */
            call_env->symbols = cons(make_symbol(param_sym->v.sym), call_env->symbols);
            call_env->values = cons(car(a), call_env->values);
            p = cdr(p);
            a = cdr(a);
        }
        if (p->type != T_NIL)
        {
            fprintf(stderr, "ERROR: parameter list must terminate with nil\n");
            return NULL;
        }
        if (a->type != T_NIL)
        {
            fprintf(stderr, "ERROR: too many arguments supplied\n");
            return NULL;
        }
    }
    // Case B: single symbol parameter (varargs-style not implemented, but single arg binding)
    else if (params->type == T_SYMBOL)
    {
        /* bind entire args list to the symbol as a local binding in call_env */
        sexpr *arg_value = NULL;
        if (eval_args_head->type == T_CONS)
        {
            arg_value = car(eval_args_head);
        }
        else if (eval_args_head->type == T_NIL)
        {
            fprintf(stderr, "ERROR: too few arguments supplied\n");
            return NULL;
        }
        else
        {
            arg_value = eval_args_head; // single value
        }
        call_env->symbols = cons(make_symbol(params->v.sym), call_env->symbols);
        call_env->values = cons(arg_value, call_env->values);
    }
    else if (params->type == T_NIL)
    {
        // no parameters expected
        if (arg_iter->type != T_NIL)
        {
            fprintf(stderr, "ERROR: too many arguments supplied\n");
            return NULL;
        }
    }
    else
    {
        fprintf(stderr, "ERROR: invalid parameter specification\n");
        return NULL;
    }

    sexpr *body = fn->v.func.body;
    sexpr *result = NULL;
    while (body->type == T_CONS)
    {
        result = evaluate(car(body), call_env);
        if (!result)
        {
            return NULL;
        }
        body = cdr(body);
    }
    if (body->type != T_NIL)
    {
        fprintf(stderr, "ERROR: function body must be a proper list\n");
        return NULL;
    }
    return result ? result : make_nil();
}

// EVALUATION LOGIC

sexpr *evaluate(sexpr *expr, Env *env)
{
    if (expr->type == T_LONG || expr->type == T_DOUBLE || expr->type == T_STRING)
    {
        return expr;
    }
    else if (expr->type == T_NIL)
    {
        return make_nil();
    }
    else if (expr->type == T_SYMBOL)
    {
        sexpr *val = env_lookup(env, expr->v.sym);
        if (!val)
        {
            fprintf(stderr, "ERROR: unbound symbol %s\n", expr->v.sym);
            return NULL;
        }
        return val;
    }
    else if (expr->type == T_CONS)
    {
        sexpr *op = car(expr);
        sexpr *args = cdr(expr);
        if (!op)
        {
            fprintf(stderr, "ERROR: malformed expression\n");
            return NULL;
        }
        if (op->type == T_SYMBOL)
        {
            const char *name = op->v.sym;
            if (strcmp(name, "add") == 0 || strcmp(name, "+") == 0)
            {
                return add(args, env);
            }
            else if (strcmp(name, "sub") == 0 || strcmp(name, "-") == 0)
            {
                return subtract(args, env);
            }
            else if (strcmp(name, "mul") == 0 || strcmp(name, "*") == 0)
            {
                return multiply(args, env);
            }
            else if (strcmp(name, "div") == 0 || strcmp(name, "/") == 0)
            {
                return divide(args, env);
            }
            else if (strcmp(name, "mod") == 0 || strcmp(name, "\%") == 0)
            {
                return modulus(args, env);
            }
            else if (strcmp(name, "lt") == 0 || strcmp(name, "<") == 0)
            {
                return less_than(args, env);
            }
            else if (strcmp(name, "gt") == 0 || strcmp(name, ">") == 0)
            {
                return greater_than(args, env);
            }
            else if (strcmp(name, "lte") == 0 || strcmp(name, "<=") == 0)
            {
                return less_than_equal(args, env);
            }
            else if (strcmp(name, "gte") == 0 || strcmp(name, ">=") == 0)
            {
                return greater_than_equal(args, env);
            }
            else if (strcmp(name, "eq") == 0 || strcmp(name, "==") == 0)
            {
                return equal(args, env);
            }
            else if (strcmp(name, "equal?") == 0)
            {
                return equal_any(args, env);
            }
            else if (strcmp(name, "not") == 0 || strcmp(name, "!=") == 0)
            {
                return not_equal(args, env);
            }
            else if (strcmp(name, "q") == 0)
            {
                printf("Goodbye!\n");
                exit(EXIT_SUCCESS);
            }
            else if (strcmp(name, "and") == 0)
            {
                return and(args, env);
            }
            else if (strcmp(name, "or") == 0)
            {
                return or(args, env);
            }
            else if (strcmp(name, "if") == 0)
            {
                return if_lisp(args, env);
            }
            else if (strcmp(name, "car") == 0)
            {
                if (args->type != T_CONS || cdr(args)->type != T_NIL)
                {
                    fprintf(stderr, "ERROR: car requires exactly one argument\n");
                    return NULL;
                }
                sexpr *val = evaluate(car(args), env);
                if (!val)
                    return NULL;
                if (val->type != T_CONS)
                {
                    fprintf(stderr, "ERROR: car called on non-list\n");
                    return NULL;
                }
                return car(val);
            }
            else if (strcmp(name, "cdr") == 0)
            {
                if (args->type != T_CONS || cdr(args)->type != T_NIL)
                {
                    fprintf(stderr, "ERROR: cdr requires exactly one argument\n");
                    return NULL;
                }
                sexpr *val = evaluate(car(args), env);
                if (!val)
                    return NULL;
                if (val->type != T_CONS)
                {
                    fprintf(stderr, "ERROR: cdr called on non-list\n");
                    return NULL;
                }
                return cdr(val);
            }
            else if (strcmp(name, "cons") == 0)
            {
                if (args->type != T_CONS || cdr(args)->type != T_CONS || cdr(cdr(args))->type != T_NIL)
                {
                    fprintf(stderr, "ERROR: cons requires exactly two arguments\n");
                    return NULL;
                }
                sexpr *a = evaluate(car(args), env);
                if (!a)
                    return NULL;
                sexpr *b = evaluate(car(cdr(args)), env);
                if (!b)
                    return NULL;
                return cons(a, b);
            }
            else if (strcmp(name, "set") == 0)
            {
                sexpr *sym = car(args);
                sexpr *val_expr = car(cdr(args));
                if (!sym || sym->type != T_SYMBOL)
                {
                    fprintf(stderr, "ERROR: set requires a symbol as first argument\n");
                    return NULL;
                }
                sexpr *val = evaluate(val_expr, env);
                if (!val)
                {
                    return NULL;
                }
                set(env, sym, val);
                return val;
            }
            else if (strcmp(name, "define") == 0)
            {
                sexpr *fn_name = car(args);
                sexpr *params = car(cdr(args));
                sexpr *body = cdr(cdr(args));
                if (!fn_name || fn_name->type != T_SYMBOL)
                {
                    fprintf(stderr, "ERROR: define requires a symbol as first argument\n");
                    return NULL;
                }
                // Supports two forms:
                // (define name (lambda (params) body...)) -> evaluate the lambda and store the function
                // (define name (param1 param2 ...) body...) -> create function from params/body
                // had to create functionality this way to support test case provided in lambda sprint document
                if (params && params->type == T_CONS && car(params) && car(params)->type == T_SYMBOL && strcmp(car(params)->v.sym, "lambda") == 0)
                {
                    sexpr *fn_obj = evaluate(params, env);
                    if (!fn_obj)
                    {
                        return NULL;
                    }
                    if (fn_obj->type != T_FUNCTION)
                    {
                        fprintf(stderr, "ERROR: define lambda did not produce a function\n");
                        return NULL;
                    }
                    set(env, fn_name, fn_obj);
                    return fn_name;
                }
                // If the second argument is an expression (a list) and there is no body,
                // treat (define name <expr>) as "evaluate <expr> and bind the result to name".
                if (params && params->type == T_CONS && (body == NULL || body->type == T_NIL))
                {
                    sexpr *val = evaluate(params, env);
                    if (!val)
                        return NULL;
                    set(env, fn_name, val);
                    return fn_name;
                }
                // otherwise expect a parameter list and body
                if (!is_list(params))
                {
                    fprintf(stderr, "ERROR: define requires a list of parameters as second argument\n");
                    return NULL;
                }
                if (!body)
                {
                    fprintf(stderr, "ERROR: define requires a body expression\n");
                    return NULL;
                }
                define(env, fn_name, params, body);
                return fn_name;
            }
            else if (strcmp(name, "lambda") == 0)
            {
                sexpr *params = car(args);
                sexpr *body = cdr(args);
                if (!is_list(params))
                {
                    fprintf(stderr, "ERROR: lambda requires a list of parameters as first argument\n");
                    return NULL;
                }
                if (!body)
                {
                    fprintf(stderr, "ERROR: lambda requires a body expression\n");
                    return NULL;
                }
                return lambda(env, params, body);
            }
            else if (strcmp(name, "quote") == 0)
            {
                return car(args);
            }
            else if (strcmp(name, "cond") == 0)
            {
                return cond(args, env);
            }
            else if (strcmp(name, "nil?") == 0)
            {
                if (args->type != T_CONS || cdr(args)->type != T_NIL)
                {
                    fprintf(stderr, "ERROR: nil? requires exactly one argument\n");
                    return NULL;
                }
                sexpr *arg = evaluate(car(args), env);
                if (!arg)
                {
                    return NULL;
                }
                return is_nil(arg) ? make_symbol("t") : make_nil();
            }
            else if (strcmp(name, "true?") == 0)
            {
                if (args->type != T_CONS || cdr(args)->type != T_NIL)
                {
                    fprintf(stderr, "ERROR: true? requires exactly one argument\n");
                    return NULL;
                }
                sexpr *arg = evaluate(car(args), env);
                if (!arg)
                {
                    return NULL;
                }
                return is_true(arg) ? make_symbol("t") : make_nil();
            }
            else if (strcmp(name, "list?") == 0)
            {
                if (args->type != T_CONS || cdr(args)->type != T_NIL)
                {
                    fprintf(stderr, "ERROR: list? requires exactly one argument\n");
                    return NULL;
                }
                sexpr *arg = evaluate(car(args), env);
                if (!arg)
                {
                    return NULL;
                }
                return is_list(arg) ? make_symbol("t") : make_nil();
            }
            else if (strcmp(name, "number?") == 0)
            {
                if (args->type != T_CONS || cdr(args)->type != T_NIL)
                {
                    fprintf(stderr, "ERROR: number? requires exactly one argument\n");
                    return NULL;
                }
                sexpr *arg = evaluate(car(args), env);
                if (!arg)
                {
                    return NULL;
                }
                return is_number(arg) ? make_symbol("t") : make_nil();
            }
            else if (strcmp(name, "symbol?") == 0)
            {
                if (args->type != T_CONS || cdr(args)->type != T_NIL)
                {
                    fprintf(stderr, "ERROR: symbol? requires exactly one argument\n");
                    return NULL;
                }
                sexpr *arg = evaluate(car(args), env);
                if (!arg)
                {
                    return NULL;
                }
                return is_symbol(arg) ? make_symbol("t") : make_nil();
            }
            else if (strcmp(name, "string?") == 0)
            {
                if (args->type != T_CONS || cdr(args)->type != T_NIL)
                {
                    fprintf(stderr, "ERROR: string? requires exactly one argument\n");
                    return NULL;
                }
                sexpr *arg = evaluate(car(args), env);
                if (!arg)
                {
                    return NULL;
                }
                return is_string(arg) ? make_symbol("t") : make_nil();
            }
            else if (strcmp(name, "equal?") == 0)
            {
                return equal_any(args, env);
            }
            else
            {
                sexpr *fn = evaluate(op, env);
                if (!fn)
                {
                    return NULL;
                }
                if (fn->type == T_FUNCTION)
                {
                    return apply_function(fn, args, env);
                }
                fprintf(stderr, "ERROR: %s is not callable; evaluated value type=%d", name, fn ? fn->type : -1);
                if (fn)
                {
                    if (fn->type == T_SYMBOL)
                        fprintf(stderr, " sym=%s", fn->v.sym);
                    else if (fn->type == T_LONG)
                        fprintf(stderr, " long=%ld", fn->v.l);
                    else if (fn->type == T_DOUBLE)
                        fprintf(stderr, " double=%f", fn->v.d);
                    else if (fn->type == T_NIL)
                        fprintf(stderr, " nil");
                }
                fprintf(stderr, "\n");
                return NULL;
            }
        }
        else
        {
            sexpr *fn = evaluate(op, env);
            if (!fn)
            {
                return NULL;
            }
            if (fn->type == T_FUNCTION)
            {
                return apply_function(fn, args, env);
            }
            fprintf(stderr, "ERROR: expression is not callable; evaluated value type=%d", fn ? fn->type : -1);
            if (fn)
            {
                if (fn->type == T_SYMBOL)
                    fprintf(stderr, " sym=%s", fn->v.sym);
                else if (fn->type == T_LONG)
                    fprintf(stderr, " long=%ld", fn->v.l);
                else if (fn->type == T_DOUBLE)
                    fprintf(stderr, " double=%f", fn->v.d);
                else if (fn->type == T_NIL)
                    fprintf(stderr, " nil");
            }
            fprintf(stderr, "\n");
            return NULL;
        }
    }
    return NULL;
}