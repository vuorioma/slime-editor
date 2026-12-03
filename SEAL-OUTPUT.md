# SEAL output

Evaluating a SEAL file (`SEAL.md`) gives its **output**: the main shape as a plain tree of built-in nodes. The engine
reads only the output, so any program can make shapes by writing it directly, with no SEAL source at all. It is still
S-expressions, in one canonical form:

- **One form per shape:** `(shape name (params ...) body (proxy body)?)`. `body` is a single node. A parameter is
  `(name default)`, or a bare name for a bone.
- **Only built-in nodes.** Every `def`, `let`, `for`, helper call and `import` is gone: names are replaced by their
  values, loops by their copies, calls by their bodies. A union is always written `(union ...)`, never as a bare
  list. `split` stays, as written.
- **Every optional argument written out**, with its default where the source left it out. Required arguments stay
  positional; the shapes come last.
- **Constants are folded to numbers.** Only what depends on a run-time parameter stays an expression, naming the
  parameter: `(* 0.5 (y size))`. An `if` stays only if its condition is run time.

The engine works out everything else from the tree: each part's bounds, as the parameters and bones change, and which
subtrees a point can skip.

The crate of `SEAL.md`, evaluated:

```lisp
(shape "crate"
  (params (size [1 1 1]))
  (translate (vec3 0 (* 0.5 (y size)) 0)
    (union
      (materialize "wood"
        (paint "dark-wood"
          (union
            (translate (vec3 0 (* -0.4 (y size)) 0) (box (vec3 (+ (x size) 0.1) 0.006 (+ (z size) 0.1)) :round 0))
            (translate (vec3 0 (* -0.2 (y size)) 0) (box (vec3 (+ (x size) 0.1) 0.006 (+ (z size) 0.1)) :round 0))
            (translate (vec3 0 0 0) (box (vec3 (+ (x size) 0.1) 0.006 (+ (z size) 0.1)) :round 0))
            (translate (vec3 0 (* 0.2 (y size)) 0) (box (vec3 (+ (x size) 0.1) 0.006 (+ (z size) 0.1)) :round 0))
            (translate (vec3 0 (* 0.4 (y size)) 0) (box (vec3 (+ (x size) 0.1) 0.006 (+ (z size) 0.1)) :round 0)))
          (box size :round 0)))
      (materialize "iron"
        (box-frame (+ size 0.01) 0.04))))
  (proxy
    (translate (vec3 0 (* 0.5 (y size)) 0)
      (box size :round 0))))
```

The `for` became five boxes, `(* 0.2 i (y size))` was folded for each `i`, and the default `:round 0` was written
out. Output follows the same limits as source; a program that writes it directly gets the same errors when the
engine reads it.
