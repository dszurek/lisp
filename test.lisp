; test.lisp - comprehensive interpreter tests
; Each test uses (assert expected expression). At the end the script prints a
; summary list: ("Passed" <num> "Failed" <num>).

; initialize counters and failures list in a small init function to avoid printing numeric returns
(define __init () (set __pass 0) (set __fail 0) (set __fails ()) '())
(__init)

; record a failure with label, expected and actual values
(define record-failure (label expected actual)
	(set __fail (add __fail 1))
	(set __fails (cons (cons label (cons expected (cons actual ()))) __fails))
	'())

; remove simple assert and expose labeled assert as `assert`
(define assert (label expected actual)
  (if (equal? expected actual)
      (set __pass (add __pass 1))
      (record-failure label expected actual))
  '())

; helpers
(define make-adder (a) (lambda (b) (add a b)))


; tests
(assert "add 40+2" 42 (add 40 2))

(define square (lambda (x) (mul x x)))
(assert "square 5" 25 (square 5))

(define add3 (make-adder 3))
(assert "add3 5" 8 (add3 5))

(assert "cons builds list" '(1 2 3) (cons 1 (cons 2 (cons 3 ()))))
(assert "car first" 1 (car (cons 1 (cons 2 ()))))
(assert "cdr rest" '(2 3) (cdr (cons 1 (cons 2 (cons 3 ())))))
(assert "cdr singleton -> ()" '() (cdr (cons 1 ())))

(define sum3 (lambda (a b c) (add a b c)))
(assert "sum3" 21 (sum3 1 2 18))

(define fact (n)
  (cond (lte n 1) 1
      't (mul n (fact (sub n 1)))))
(assert "fact 5" 120 (fact 5))

(define map (f L)
  (cond (nil? L) ()
      't (cons (f (car L)) (map f (cdr L)))))
(assert "map double" '(2 4 6) (map (lambda (x) (mul x 2)) '(1 2 3)))
(assert "map square" '(1 4 9) (map square '(1 2 3)))

(define fold (f acc L)
  (cond (nil? L) acc
      't (fold f (f acc (car L)) (cdr L))))
(define addf (lambda (a b) (add a b)))
(assert "fold 10..40" 100 (fold addf 0 '(10 20 30 40)))

; quoting and lists
(assert "quote symbol hello" 'hello 'hello)
(assert "quote list abc" '(a b c) '(a b c))

; empty list
(assert "empty list eq" '() '())

; mixed types
(assert "mixed types" '("x" 3 4.5) (cons "x" (cons 3 (cons 4.5 ()))))

; additional test cases
(assert "int vs float add" 3 (add 1 2.0))
(assert "div integer" 2 (div 6 3))
(assert "modulo" 1 (mod 5 2))
(assert "eq numbers" 't (eq 5 5))
(assert "lt true" 't (lt 1 2))
(assert "gte false" '() (gte 1 2))
(assert "and truthy" 't (and 't 't))
(assert "or short-circuit" 't (or '() 't))
(assert "number? long" 't (number? 42))
(assert "number? double" 't (number? 4.5))
(assert "string? true" 't (string? "hello"))
(assert "symbol? true" 't (symbol? 'a))
(assert "list? empty" 't (list? '()))
(assert "list? cons" 't (list? (cons 1 (cons 2 ()))))
(assert "quote symbol" 'a (quote a))
(assert "quote list" '(1 2 3) (quote (1 2 3)))
(assert "dotted car" 1 (car '(1 . 2)))
(assert "dotted cdr" 2 (cdr '(1 . 2)))
(assert "nested list equality" '((1) 2) '((1) 2))
(assert "closure add5" 9 ((make-adder 5) 4))
(assert "fold sum" 100 (fold addf 0 '(10 20 30 40)))



; ------------------ Complex multi-line function tests ------------------

; append two lists (multi-line body)
(define append (a b)
  (cond (nil? a) b
      't (cons (car a) (append (cdr a) b))))
(assert "append simple" '(1 2 3 4) (append '(1 2) '(3 4)))

; flatten nested lists
(define flatten (L)
  (if (nil? L)
      ()
      (if (list? (car L))
          (append (flatten (car L)) (flatten (cdr L)))
          (cons (car L) (flatten (cdr L))))))
(assert "flatten nested" '(1 2 3 4) (flatten '((1 2) (3 4))))

; filter: keep elements where predicate returns true (use lambdas to avoid passing named function)
(define filter (pred L)
  (if (nil? L)
      ()
      (if (pred (car L))
          (cons (car L) (filter pred (cdr L)))
          (filter pred (cdr L)))))
(assert "filter evens" '(2 4 6) (filter (lambda (n) (eq (mod n 2) 0)) '(1 2 3 4 5 6)))

; quicksort (simple implementation)
; quicksort without let: use (car L) and (cdr L) inline
(define quicksort (L)
  (if (nil? L)
      ()
      (append (quicksort (filter (lambda (x) (lt x (car L))) (cdr L)))
              (cons (car L) (quicksort (filter (lambda (x) (gte x (car L))) (cdr L)))))))
(assert "quicksort small" '(1 2 3 4 5) (quicksort '(3 5 1 4 2)))

; mutual recursion: even? and odd?
(define even? (n)
  (cond (lte n 0) (eq n 0)
      't (odd? (sub n 1))))
(define odd? (n)
  (cond (lte n 0) '()
      't (even? (sub n 1))))
(assert "even? 4" 't (even? 4))
(assert "odd? 5" 't (odd? 5))

; tail-recursive factorial
(define fact-tail (n acc)
  (cond (lte n 1) acc
      't (fact-tail (sub n 1) (mul n acc))))
(assert "fact-tail 6" 720 (fact-tail 6 1))

; closure that keeps a counter (make-counter)
; make-counter uses parameter to hold state (no let required)
(define make-counter (init)
  (lambda () (set init (add init 1)) init))
(define cnt (make-counter 0))
(assert "counter 1" 1 (cnt))
(assert "counter 2" 2 (cnt))

; end complex tests

(cons "Summary" (cons (cons "Passed:" __pass) (cons (cons "Failed:" __fail) (cons (cons "Failures:" __fails) ()))))