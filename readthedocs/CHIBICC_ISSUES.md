# Embedded C front end (chibicc) issues

Tested 2026-12-24 at commit `e8cc6341`.
Scope: `ravicomp/src/chibicc/`, and the code in `ravicomp/src/codegen.c` that calls it. This is a
companion to `COMPILER_ISSUES.md`; it uses its own ids (`CC-n`) so that the numbering of the two
files does not clash. CC-1 is the same issue as Bug-13 (#286). All the `CC-n`
issues are fixed. Some related problems outside chibicc are open; see the summary.

## How Ravi uses chibicc

chibicc only parses and checks embedded C. It does not generate code. Ordinary Ravi code never
reaches it, and neither does the C that Ravi generates for the rest of a function. The text that
is compiled is always the C text itself, which goes to the MIR C compiler (c2mir), or to an external
compiler when generating C ahead of time.

| Ravi construct | Entry point in `codegen.c` | What is parsed | What the result is used for |
|---|---|---|---|
| `C__decl [[...]]` | `emit_C__decl` (3719) | `Embedded_C_header` + all `C__decl` text | `analyze_C_declarations`: rejects pointers, unions and objects |
| `C__unsafe(...) [[...]]` | `emit_op_C__unsafe` (3100), `analyze_C_code` (2920) | as above + dummy variables, then the user code wrapped with the variable loads and stores | `walk_node`: rejects function calls, `return` and computed `goto` |
| `C__new(name, size)` | `emit_op_C__new` (3177) | `Embedded_C_header` + all `C__decl` text | finds the type, and whether it has a flexible array member |

Consequences:

- Sizes, offsets and constant values that chibicc computes are not used in the output. A wrong value
  matters only if it makes chibicc reject valid code or crash. No case was found where chibicc
  silently changes the result of valid embedded C.
- The bugs that matter are therefore: crashes on input that should give an error message; valid C that
  is rejected; and code that should be rejected but is accepted.
- A crash happens while compiling the chunk and ends the process, so `pcall` does not help.
- Ravi depends on the tokenizer, the parser, `C_add_type` and the constant evaluator. There is no
  preprocessor; upstream steps that live there are missing (see CC-19).
- All chibicc memory comes from a dlmalloc arena (`create_mspace`). ASAN does not see overflows inside an
  arena, so a normal Debug/ASAN build misses several of the bugs below.

## Method

- Built Release and Debug/ASAN (`-DLTESTS=OFF`), Linux x86-64, gcc, MIR backend, outside the repository.
- Every reproducer below was run on the **unmodified Release** build, each in its own process. "Crash"
  means the process was killed by the signal shown.
- CC-1 stops every embedded-C test in the unmodified Debug/ASAN build. To look further, a scratch copy was used
  with `C_equal` corrected, the arena replaced by `malloc`, and UBSAN enabled. Locations come from that build;
  line numbers are those of the unmodified source.
- 85 small valid C snippets were compiled by both gcc and Ravi and the results compared.
- About 100,000 mutated snippets were run through the parser with ASAN and UBSAN. All failures
  were cases of the bugs below.
- Two threads were run through the parser under ThreadSanitizer (CC-27).
- The proposed fixes marked "prototyped" were tried in another scratch copy: the reproducer then gave a normal
  error message or the correct result under ASAN and UBSAN, and the five embedded-C tests (`54` to `57` and `83`) passed.

To run a reproducer, save it as `x.lua` and use:

```text
ravi -e "local f = compiler.loadfile('x.lua') print(pcall(f))"
```

Priorities are as in `COMPILER_ISSUES.md`: P1 = silent wrong result or memory unsafety in ordinary code;
P2 = crash, hang or wrong result in edge cases, or valid code rejected; P3 = minor divergence or
diagnostic quality.

## Summary

| Id | Pri | Issue | Status |
|---|---|---|---|
| CC-1 (Bug-13 #286) | P2 | Out-of-bounds read in `C_equal` (ASAN) | Fixed |
| CC-2 #301 | P2 | A `//` comment at the end of embedded C crashes the compiler | Fixed |
| CC-3 #301 | P2 | A missing `}` in `C__unsafe` crashes the compiler | Fixed |
| CC-4 #301 | P2 | An invalid number crashes: `longjmp` to a function that has returned | Fixed |
| CC-5 #302 | P2 | `return` and function calls are not detected in loops, `switch` and member access | Fixed |
| CC-6 #301 | P2 | A call through a function pointer, or a variable length array, crashes | Fixed |
| CC-7 #303 | P2 | Initialising a large array overflows the C stack | Fixed |
| CC-8 #301 | P2 | Division by zero in a constant expression raises SIGFPE | Fixed |
| CC-9 #301 | P2 | A struct that contains itself causes infinite recursion | Fixed |
| CC-10 #303 | P2 | An unnamed bit-field crashes member lookup | Fixed |
| CC-11 #301 | P2 | `number - pointer` crashes | Fixed |
| CC-12 #301 | P2 | A negative array designator reads out of bounds | Fixed |
| CC-13 #303 | P2 | Initialising a wider array from a string reads out of bounds | Fixed |
| CC-14 #301 | P2 | Initialising a union that has no members crashes | Fixed |
| CC-15 #301 | P2 | An address in an integer constant expression crashes | Fixed |
| CC-16 #301 | P2 | Bit-field of an empty struct, and `aligned(0)`, raise SIGFPE | Fixed |
| CC-17 #301 | P2 | `C__new` crashes without a `C__decl`, or on an empty or incomplete struct | Fixed |
| CC-18 #302 | P2 | `C__decl` restrictions are not applied to arrays, or to short names | Fixed |
| CC-19 #303 | P2 | Adjacent string literals are rejected | Fixed |
| CC-20 #303 | P2 | An array size that uses `%` is treated as variable length | Fixed |
| CC-21 #303 | P2 | A compound literal cannot be followed by `[ ]`, `.` or `->` | Fixed |
| CC-22 #303 | P3 | `static long double` with an initialiser is an internal error | Fixed |
| CC-23 #303 | P2 | A block comment in `C__decl` makes every later `C__unsafe` fail | Fixed |
| CC-24 #301 | P3 | A trailing backslash in `C__decl` reads past the end of the buffer | Fixed |
| CC-25 #301 | P3 | A long error message is garbled (`va_list` used twice) | Fixed |
| CC-26 #301 | P3 | Reporting an error crashes for two constructs | Fixed |
| CC-27 #304 | P3 | Static mutable state: data races, and growth with each compile | Fixed |
| CC-28 #301 | P3 | Nested parentheses take exponential time, or overflow the stack | Fixed |
| CC-29 #303 | P2 | A cast to a pointer to a variable length array crashes when indexed | Fixed |

Related problems outside chibicc. Except for the fixed ones, these have no GitHub issue. Details are under
"Related problems outside chibicc" below.

| Id | Pri | Issue | Where | Status |
|---|---|---|---|---|
| #305 | P2 | Copying a struct ends the process | `src/ravi_mirjit.c` | Fixed |
| #306 | — | A token that exactly fills the lexer's buffer fails an assertion | `membuf.h` | Fixed |
| #332 | P1 | The `len` of a userdata is wrong in embedded C | `codegen.c` | Fixed |
| — | — | A large local array crashes on Windows | MIR | Open |
| — | — | Dividing the smallest integer by -1 in a constant expression raises SIGFPE | c2mir | Open |
| — | — | A `static` function declared inside embedded C crashes | c2mir | Open |
| — | — | A long expression or deeply nested blocks overflow the stack | c2mir | Open |
| — | — | A local array initialised from `u"..."` or `U"..."` has wrong values | c2mir | Open |
| — | — | Some valid literals are rejected or misread | c2mir | Open |
| — | — | Data race when two threads create the first allocator of the process | `src/ravi_alloc.c` | Open |
| — | — | Data race in `patterns_init`; all threads write the same values | MIR | Open |

GitHub issues: #301 invalid input crashes the compiler; #302 forbidden code is accepted; #303 valid C is
rejected or crashes; #304 static mutable state. Two related problems outside chibicc are #305 and #306, see
"Related problems outside chibicc".

Suggested order: CC-1 (it blocks all other ASAN testing), then CC-2, CC-3 and CC-4, which are ordinary
typing mistakes, then CC-5, CC-6 and CC-7. CC-8 to CC-16 are small independent checks.

## Findings

### CC-1 P2 — Out-of-bounds read in `C_equal` (Bug-13, #286)

Status: fixed in `chibicc_tokenize.c`. The description below refers to the code before the fix.

Location: `chibicc_tokenize.c:139`.

```c
return memcmp(tok->loc, op, tok->len) == 0 && op[tok->len] == '\0';
```

Reproduce: run any of `tests/comptests/inputs/54_embed_C.lua` to `57_embed_C.lua`, or
`83_string_constants.lua`, in the Debug/ASAN build. All five abort with a global-buffer-overflow, a read of size 7.

**Cause.** `memcmp` may read all `tok->len` bytes of `op`, but `op` is usually a shorter literal. For the
first token of the header after `typedef long long`, `int64_t` (7 bytes) is compared with `";"` (2 bytes).
If the bytes differ early the result is still right, so Release gives correct results.
The bug is that memory past the literal is read; it occurs on almost every token.

**Fix.** The length is now compared first:

```c
return strlen(op) == (size_t)tok->len && memcmp(tok->loc, op, tok->len) == 0;
```

`strncmp(tok->loc, op, tok->len) == 0 && op[tok->len] == '\0'` is also correct. The first form is preferred because
it is easier to see that neither string is read past its end.

- Every string passed as `op` is a literal, so `strlen` is safe.
- The result does not change. The old and new expressions gave the same answer for all 3,249 pairs of 57 operators,
  keywords and prefixes of them, using buffers large enough for the old one. The token at the end of the
  input has length 0 and still matches nothing.
- `C_skip` and `C_consume` use `C_equal`, so nothing else needs to change. The other comparisons in the chibicc
  sources check the length first or use `strncmp`. `C_tokenize_buffer` (line 863) compares the first 3
  bytes of its input without checking the length, but Ravi never passes it text that short.
- The same code is in upstream chibicc.

**Results.** On Linux in the Debug/ASAN build, the five tests above abort without the fix and pass with
it. All of `tests/comptests/test.lua` also passes: on Linux in Release and Debug/ASAN, with no ASAN reports, and on
Windows in Release.

**Tests.** No new test is needed. The five tests already reach this code, and pass in a normal build with or without
the fix because the result is right. Running `tests/comptests/test.lua` in a Debug/ASAN build is the regression test.

### CC-2 P2 — A `//` comment at the end of embedded C crashes the compiler

Location: `codegen.c`, `emit_op_C__unsafe` (3120–3122); `chibicc_tokenize.c:561`, `C_tokenize`.

```lua
local i: integer = 3
C__unsafe(i) [[ i = 9; // done]]
return i
-- expected: 9      compiled: crash, SIGSEGV
```

```lua
C__decl [[ typedef struct { int a; } Foo; // trailing]]
return 1
-- expected: 1      compiled: crash, SIGSEGV
```

**Cause.** There are two parts.

1. The code generator puts ` }` straight after the user's text, on the same line, so the comment hides the closing
   brace. The block is then unclosed, and CC-3 turns that into a crash.
2. The loop that skips a line comment stops only at a newline. In `C__decl` the comment may be the last
   thing in the buffer, so the loop runs past the terminating NUL (ASAN: heap-buffer-overflow).

Status: fixed. The description above refers to the code before the fix.

**Fix.** Three small changes:

1. `chibicc_tokenize.c`, `C_tokenize`: the comment loop also stops at the end of the text,
   `while (*p && *p != '\n')`.
2. `codegen.c`, `emit_op_C__unsafe`: emit `"\n }\n"` instead of `" }\n"` after the user's code.
3. `linearizer.c`, `add_C_declaration`: add `"\n"` after each `C__decl` text. Otherwise a comment at the end of one
   `C__decl` hides the start of the next.

This adds a line break to the generated C after each snippet, so `expected/codegen_ops.c` was updated. Nothing else in it
changed. It also stops the reproducer of CC-24 reading past the end of the text: the backslash is now followed by a newline,
which C treats as a line continuation, so the code is accepted.

### CC-3 P2 — A missing `}` in `C__unsafe` crashes the compiler

Location: `chibicc_parse.c:1762`, `compound_stmt`.

```lua
local i: integer = 3
C__unsafe(i) [[
 if (i) { i = 4;
]]
return i
-- expected: a syntax error      compiled: crash, SIGSEGV
```

**Cause.** In embedded mode the loop also ends at end of input. The function then does `*rest = tok->next`, but the
end-of-input token has no next token, so the enclosing block continues with a NULL token.
Ending at end of input is only meant for the outermost block, which Ravi passes without its opening brace.

Status: fixed. The description above refers to the code before the fix.

**Fix**, in `chibicc_parse.c`. The special case is only needed because `C_parse_compound_statement` passes the
opening `{` to `compound_stmt`, which expects it to have been read already. So:

1. `C_parse_compound_statement` reads the `{`, and checks that nothing follows the matching `}`:

```c
tok = C_skip(parser, tok, "{");
C_Node *node = compound_stmt(parser, &tok, tok);
if (tok->kind != TK_EOF)
  C_error_tok(parser, tok, "unexpected code after the closing '}'");
return node;
```

2. The loop in `compound_stmt` is the same as in upstream chibicc again, plus a check for the end of input:

```c
while (!C_equal(tok, "}")) {
  if (tok->kind == TK_EOF)
    C_error_tok(parser, tok, "expected '}'");
```

An extra `}` is now reported clearly as well. Before, chibicc stopped at it and did not check the rest of the code. That
gave a misleading error, or passed the code to c2mir unchecked: in `C__unsafe(i) [[ } } } printf("x"); { { { ]]` the call was not
detected, and only c2mir's syntax errors stopped it.

The earlier suggestion, to report an error in `compound_stmt` unless it is the outermost block, also fixes the crash, but keeps
the special case and does not detect an extra `}`.

### CC-4 P2 — An invalid number crashes

Location: `chibicc_tokenize.c:512`, `C_convert_pp_tokens`; called from `codegen.c` at 2957, 2969, 3198 and 3743.

```lua
local i: integer = 3
C__unsafe(i) [[ i = 1abc; ]]
return i
-- expected: "invalid numeric constant"      compiled: crash, SIGSEGV
```

**Cause.** Errors are reported with `longjmp(parser->env)`. `C_tokenize_buffer` and `C_parse` each call
`setjmp`, but `C_convert_pp_tokens` is called between them and does not. The jump goes back into
`C_tokenize_buffer`, which has already returned. That is undefined behaviour.

Status: fixed. The description above refers to the code before the fix.

**Fix.** The conversion is now called at the end of `C_tokenize_buffer`, where the `setjmp` is still valid, and the four calls in
`codegen.c` are removed. The function is now static, as `convert_pp_tokens`. All four callers did the conversion straight after
`C_tokenize_buffer`, and already check that for `NULL`, so nothing else is needed.

The earlier suggestion, to give `C_convert_pp_tokens` its own `setjmp` and check its result in four places, also works but is more code.

### Results and tests for CC-2, CC-3 and CC-4

- The reproducers above now give the right result or an error message, on Windows (Release) and Linux (Release and Debug/ASAN).
- The new test passes in the same builds. Without the fixes the compiler crashes.
- A snippet that uses structs, strings, loops and `switch` was cut short at every character, and each piece tried as it is, with
  `//` added and with `}` added. This gave 912 programs. None of them crashed or gave an ASAN report.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

**Tests.** `tests/comptests/inputs/102_embed_C_errors.lua`: valid code that ends in a comment, nested blocks and numbers; and
eleven snippets with a missing or extra brace or an invalid number, which must raise an error and leave the compiler working.
It is listed in `tests.lua` with `stop = true`.

### CC-5 P2 — `return` and function calls are not detected in loops, `switch` and member access

Location: `codegen.c:2766`, `walk_node`.

```lua
local i: integer = 3
C__unsafe(i) [[ for (;;) { return 0; } ]]
return i
-- expected: "Trying to return from embedded C code is not allowed"
-- compiled: accepted; pcall(f) then returns no values at all, not even its status
```

```lua
local i: integer = 3
C__unsafe(i) [[
 switch (i) { case 3: i = 7; return 0; }
]]
return i
-- same as above
```

```lua
local i: integer = 3
C__unsafe(i) [[
 int abs(int);
 for (int k = 0; k < 1; k++) { i = abs(-5); }
]]
return i
-- expected: "Calling functions from embedded C code is not allowed"
-- compiled: "import of undefined item abs", and the process exits (see "Related" below)
```

Outside a loop the same `return` and call are correctly rejected.

**Cause.** `walk_node` does not visit every child:

- `ND_FOR` (also used for `while`) visits the init, condition and increment, but not the body (`node->then`).
- `ND_SWITCH` visits only the statement attached to each `case`, so later statements in the case are missed.
- `ND_MEMBER` does not visit the expression before the `.`, so the call in `f().a` is missed.

`ND_CAS` and `ND_EXCH` also do not visit their operands.

`goto` in user code, for example `goto Lraise_error`, is also accepted, although `ravi-reference.rst`
says it is not allowed. Owner's decision: it must be rejected. The check in `walk_node` is commented out
because the code that Ravi generates around the user's text also uses `goto` (`emit_userdata_C_variable_load`
emits `goto Lraise_error`), and the two are parsed together.

Status: fixed. The description above refers to the code before the fix.

**Fix**, in `codegen.c`. `return` and `goto` are now checked in a different way from function calls.

1. **`return` and `goto`.** These are keywords, so it is enough to look for them in the tokens of the user's text. A new function
   calls `C_tokenize_buffer` on a copy of the text, before anything is added to it, and reports each one:

```c
static int check_C_keywords(C_Parser *parser, char *user_code)
{
	int status = 0;
	C_Token *tok = C_tokenize_buffer(parser, user_code);
	if (tok == NULL)
		return -1;
	for (; tok->kind != TK_EOF; tok = tok->next) {
		if (tok->kind == TK_KEYWORD && (C_equal(tok, "return") || C_equal(tok, "goto"))) {
			C_warn_tok(parser, tok, "'%.*s' is not allowed in embedded C code", tok->len, tok->loc);
			status = -1;
		}
	}
	return status;
}
```

   `analyze_C_code` calls it first, so it gets the user's text as an extra argument. The cases for `ND_RETURN`, `ND_GOTO` and
   `ND_GOTO_EXPR` in `walk_node` were no longer needed and are removed.

2. **Function calls.** `walk_node` now visits `node->then` for `ND_FOR` and `ND_SWITCH` (which includes all the cases), `node->lhs` for
   `ND_MEMBER`, and the operands of `ND_CAS` and `ND_EXCH`.

- **Why not check `return` and `goto` in `walk_node`.** chibicc drops some code from the tree, such as an initialiser that is replaced
  by a later one. `int a[1] = { [0] = ({ return 0; 1; }), [0] = 2 };` returns when run, but `walk_node` cannot see it.
- **Why not find `goto` by its position in the generated code.** This was the earlier suggestion. The tokenizer changes the text in
  place, so recorded positions move. Also, chibicc uses `ND_GOTO` for `break` and `continue`, so these would have been
  rejected in loops.
- The message now shows the line, numbered from the start of the user's text. Names, strings and comments that contain
  `return` or `goto` are still accepted.

**Not fixed by this.** A function call in a dropped initialiser is still not detected:
`int a[1] = { [0] = lua_absindex(0, 5), [0] = 2 };`. The fix for CC-6 covers it. A name that is the start of a built-in name, such as `f`, is still
accepted, which is CC-18.

**Results.** The three programs above are rejected with the expected
kind of message. The new test passes on Windows (Release) and Linux (Release and Debug/ASAN), and fails without the fix. No expected
output of `test_codegen.lua` changes. `tests/run_tests.sh` passes on Windows and Linux in Release, and
`tests/comptests/test.lua` on Linux in Debug/ASAN with no ASAN reports.

**Tests.** `tests/comptests/inputs/104_embed_C_jumps.lua`: nine uses of `return`, four of `goto` and five function calls that must be
rejected; and loops, `switch`, `break`, `continue` and names like `returned` that must still work.

### CC-6 P2 — A call through a function pointer, or a variable length array, crashes

Location: `codegen.c:2883`, `walk_node`, `ND_FUNCALL`.

```lua
local i: integer = 3
C__unsafe(i) [[
 int (*fp)(int) = 0;
 if (0) i = fp(1);
]]
return i
-- expected: "Calling functions from embedded C code is not allowed"
-- compiled: crash, SIGSEGV
```

```lua
local i: integer = 3
C__unsafe(i) [[
 int a[i];
 a[0] = 4;
 i = a[0];
]]
return i
-- expected: "variable size arrays are not supported" (from c2mir)
-- compiled: crash, SIGSEGV
```

**Cause.** The check uses `node->func_ty->name->loc`. The name belongs to the declaration that created the
function type, and is NULL for a function pointer and for the built-in `alloca`, which chibicc calls
to allocate a variable length array.

Status: fixed. The description above refers to the code before the fix.

**Fix.** The call is now checked in `funcall` in `chibicc_parse.c`, when it is parsed:

```c
if (parser->embedded_mode && !(fn->kind == ND_VAR && fn->ty->kind == TY_FUNC && fn->var->is_definition))
  C_error_tok(parser, fn->tok, "calling functions from embedded C code is not allowed");
```

- The code Ravi generates around the user's text calls functions such as `ivalue`. These have a body in `Embedded_C_header`, so
  `is_definition` is set. A function that the user declares has no body. If the user's code does define a function, c2mir
  rejects it. So no list of names is needed.
- A function pointer is not an `ND_VAR` of function type, so a call through one is rejected.
- chibicc does not use `funcall` for the `alloca` call it adds for a variable length array. The code therefore reaches c2mir, which reports
  `variable size arrays are not supported`. An explicit call to `alloca`, which also crashed, is rejected.
- Nothing is missed. The call in a dropped initialiser, see CC-5, is now detected.
- `walk_node` in `codegen.c` had nothing left to check, and is removed with `C_Code_Analysis`, about 160 lines.

The message now shows the line and position of the call. A call inside `sizeof`, which is not executed, is now also rejected. The
reference manual says that embedded C may not make function calls.

The earlier suggestion was to correct the check in `walk_node`. That would fix the crash, but not the dropped initialiser.

### CC-7 P2 — Initialising a large array overflows the C stack

Location: `chibicc_parse.c:1332`, `create_lvar_init`; `chibicc_type.c`, `C_add_type`.

```lua
local i: integer = 3
C__unsafe(i) [[
 char a[200000] = {0};
 i = a[5];
]]
return i
-- expected: 0      compiled: crash, SIGSEGV
```

With the default 8 MB stack, 130,000 elements work and 160,000 crash in Release. The Debug/ASAN build
fails at 100,000. The limit is lower if the stack is smaller, for example in a thread. The same array without an initialiser
is fine at 1,000,000 elements.

**Cause.** One comma expression is built per element, each nested inside the next, even for elements that have no
initialiser. `C_add_type`, and later `walk_node`, recurse once per element.

Status: fixed. The description above refers to the code before the fix.

**Fix**, in `chibicc_parse.c`. Both loops in `create_lvar_init`, for arrays and for structs, now add each value through a new function:

```c
static C_Node *append_lvar_init(C_Parser *parser, C_Node *node, C_Node *rhs, C_Token *tok) {
  if (rhs->kind == ND_NULL_EXPR)
    return node;
  node = new_binary(parser, ND_COMMA, node, rhs, tok);
  C_add_type(parser, node);
  return node;
}
```

- Elements without a value are skipped, so `{0}` adds one node instead of one per element.
- `C_add_type` returns at once for a node that already has a type. Setting the type as each value is added means that it never
  recurses through the whole list. An array with many explicit values therefore works too, which the
  earlier suggestion of only skipping elements did not achieve.
- `walk_node`, the other function that recursed, was removed by the fix for CC-6.
- `ND_MEMZERO` still represents setting the whole variable to zero. chibicc generates no code here: c2mir compiles
  the original text, so the values in the array do not depend on this change.

**Results:**

- The program above compiles. So do 1,000,000 elements with `{0}`, 200,000 explicit values, and large arrays of structs and arrays of arrays.
- On Linux in Release this also holds with a 1 MB stack. In Debug/ASAN 25,000 explicit values pass with a 1 MB stack; 200,000 took more
  than the 100 seconds allowed.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN). Without the fix the compiler crashes.
- Removing `walk_node` for CC-6 has already raised the limit: without this fix, 200,000 values now compile on Linux with an 8 MB stack, but
  still crash with 1 MB. 1,000,000 elements with `{0}` still crash on Windows, where `ravi.exe` has a 16 MB stack.
- No expected output of `test_codegen.lua` changes.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

On Windows, running the program above can still crash, for another reason. See "A large local array crashes on Windows" below.

**Tests.** `tests/comptests/inputs/106_embed_C_initializers.lua`: the values of small arrays, structs and unions with
partial and designated initialisers, and large sparse initialisers, which are only compiled. A long list of explicit values is not
included, because of #306; it is part of the test for that issue.

### CC-8 P2 — Division by zero in a constant expression raises SIGFPE

Location: `chibicc_parse.c:1837`, `eval2`, cases `ND_DIV` and `ND_MOD`.

```lua
local i: integer = 3
C__unsafe(i) [[
 int a[1/0];
 i = 4;
]]
return i
-- expected: a compile error      compiled: crash, SIGFPE
```

```lua
C__decl [[ typedef struct { int a[4/0]; } Foo; ]]
return 1
-- same as above
```

`enum { A = 1%0 }`, `case 1/0:` and `(-9223372036854775807LL-1)/-1` crash in the same way.

Status: fixed. The description above refers to the code before the fix. Results are
below CC-12.

**Fix**, in `chibicc_parse.c`. `eval2` calls a new function, `eval_div`, for `ND_DIV` and `ND_MOD`. It evaluates both sides, then:

- reports `division by zero in constant expression` if the right side is 0;
- for signed operands, reports `overflow in constant expression` if the left side is the smallest integer and the right side is -1. C does
  not allow a constant expression to overflow. The earlier suggestion was to compute a result, but the code
  would then reach c2mir, which has the same fault.

In `chibicc_tokenize.c`, `convert_pp_int` now uses `strtoull` instead of `strtoul`. On Windows `long` has 32 bits, so chibicc read
any larger constant as 4294967295. The overflow was then not found, and valid code was rejected, for example
`int a[8589934592LL / 4294967296LL] = { [1] = 7 };`.

A division that is not in a constant expression is not affected: `i = (-9223372036854775807LL-1) / -1;` still crashes in c2mir.

### CC-9 P2 — A struct that contains itself causes infinite recursion

Location: `chibicc_parse.c:2557`, `struct_members`.

```lua
C__decl [[ struct A { int x; struct A a; }; ]]
return 1
-- expected: a compile error      compiled: crash, SIGSEGV (stack overflow)
```

```lua
local i: integer = 3
C__unsafe(i) [[
 struct A { int x; struct A; } a;
 i = a.y;
]]
return i
-- same as above
```

A likely way to hit this is forgetting the `*` in a list node.

**Cause.** A member of incomplete type is accepted. When the outer struct is finished, `struct_union_decl` copies the
result over the incomplete type (`*ty2 = *ty`), so the type now contains itself. `analyze_C_types`,
`get_struct_member` and `new_initializer` then recurse without end.

Status: fixed. The description above refers to the code before the fix. Results are
below CC-12.

**Fix**, in `chibicc_parse.c`:

1. `struct_members` calls a new function, `check_member_type`, for named and anonymous members. It reports `member has incomplete type`
   for a struct or union whose size is negative, and for an array of these: `struct A a[2];` crashes in the same way, as does `struct A a[];`.
2. `struct_union_decl` reports `redefinition of a struct, union or enum` if the tag already has a complete type in the same scope.
   Otherwise `struct A { int x; }; struct A { struct A a; };` passes the first check, and is then made to
   contain itself. c2mir already rejects redefinitions, so no valid code is affected.

Pointers to the struct, and declaring a tag again in an inner scope, still work.

**Correction, also fixed.** The redefinition check rejected some valid code. chibicc parses some declarations twice, so a struct that is defined
inside another declaration looked like a redefinition:

```lua
local i: integer = 3
C__unsafe(i) [[
 int a[sizeof(struct A { int x; })];
 i = sizeof a;
]]
return i
-- expected: 16      before the correction: "redefinition of a struct, union or enum"
```

`int (*fp)(struct A { int x; } *) = 0;` and `int a[] = { sizeof(struct A { int x; }), 2 };` failed in the same way. The type now
records the tag token where it was defined, and an error is reported only if that is a different token. It was tested
with the fixes for CC-24 to CC-28.

### CC-10 P2 — An unnamed bit-field crashes member lookup

Location: `chibicc_parse.c:2750`, `get_struct_member`; `chibicc_parse.c:998`, `struct_designator`.

```lua
local i: integer = 3
C__unsafe(i) [[
 struct { int a; int :3; int b; } s;
 s.b = 5;
 i = s.b;
]]
return i
-- expected: 5      compiled: crash, SIGSEGV
```

This is valid C, and usual when describing a hardware register or a packed format.

**Cause.** `mem->name` is NULL for an unnamed bit-field, and both functions read `mem->name->len`.
Members before the unnamed one can be found; any later one crashes.

Status: fixed. The description above refers to the code before the fix. Results are
below CC-29.

**Fix**, in `chibicc_parse.c`:

1. `get_struct_member` and `struct_designator` skip members that have no name.
2. `struct_designator` also looks inside unnamed unions, not only unnamed structs.
   `struct { union { int a; float f; }; int c; } s = {.c = 1};` crashed for the same reason.
3. Initialisers skip unnamed bit-fields, as C requires, using a new function `skip_unnamed_bitfields`. Otherwise
   `struct { int a; int :3; struct { int x, y; } p; } s = {1, {2, 3}};` is rejected, because `{2, 3}` is matched with the bit-field.

### CC-11 P2 — `number - pointer` crashes

Location: `chibicc_parse.c:2401`, `new_sub`.

```lua
local i: integer = 3
C__unsafe(i) [[
 char *p = 0;
 i = i - p;
]]
return i
-- expected: "invalid operands"      compiled: crash, SIGSEGV
```

**Cause.** `lhs->ty->base->kind` is read before checking that the left operand is a pointer. `new_add` has the check.

Status: fixed. The description above refers to the code before the fix. Results are
below CC-12.

**Fix.** In `new_sub`, report `invalid operands` if `lhs->ty->base` is NULL, before the variable length array case.
This also covers a struct or a function on the left side, such as `s - 1`, which crash in the same way.

### CC-12 P2 — A negative array designator reads out of bounds

Location: `chibicc_parse.c:979`, `array_designator`.

```lua
local i: integer = 3
C__unsafe(i) [[
 int a[3] = {[-1] = 5};
 i = a[0];
]]
return i
-- expected: a compile error      compiled: crash, SIGSEGV
```

**Cause.** Only the upper bound is checked, so `init->children[-1]` is read and then written through.

Status: fixed. The description above refers to the code before the fix.

**Fix.** In `array_designator`, also reject `*begin < 0`, with the existing message. The end of a range is already checked against the
start. Arrays without a size, nested designators and members (`.a[-1]`) all use this function.

### Results and tests for CC-8, CC-9, CC-11 and CC-12

- The programs above give the error messages described, and no longer crash.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN), and fails without the fixes.
- No expected output of `test_codegen.lua` changes.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

**Tests.** `tests/comptests/inputs/107_embed_C_invalid.lua`: thirty snippets that must be rejected, and eleven with valid divisions,
structs, subtractions and designators that must still be accepted.

### CC-13 P2 — Initialising a wider array from a string reads out of bounds

Location: `chibicc_parse.c:922`, `string_initializer`.

```lua
local i: integer = 3
C__unsafe(i) [[
 int a[] = "abcdefghijklmnopqrstuvwxyz";
 i = a[0];
]]
return i
-- expected: a compile error
-- compiled: Release reports an error from c2mir. ASAN with a malloc allocator: heap-buffer-overflow
```

**Cause.** The string data is read using the element size of the array, not of the string. Here it reads
27 `int` values from a 27-byte buffer. The overflow stays inside the arena, so the normal ASAN build does not report it.

Status: fixed. The description above refers to the code before the fix. Results are
below CC-29.

**Fix.** In `string_initializer`, report `invalid initializer` if the element type of the array is not an integer, or if the two
element sizes differ. This also replaces the "internal error" message for `char *a[] = "abc";`.

In `chibicc_tokenize.c`, `L"..."` is now read as UTF-16 on Windows, where `wchar_t` has 16 bits. chibicc always used 32 bits, so the new check
would have rejected `unsigned short a[] = L"abc";`, which c2mir accepts there.

### CC-14 P2 — Initialising a union that has no members crashes

Location: `chibicc_parse.c:1205`, `union_initializer`.

```lua
local i: integer = 3
C__unsafe(i) [[
 union V v = {1};
 i = 1;
]]
return i
-- expected: a compile error, as union V is not declared      compiled: crash, SIGSEGV
```

`union { } u = {1};` does the same.

**Cause.** `init->children[0]` is used without checking that there is a first member.

Status: fixed. The description above refers to the code before the fix. Results are
below CC-17.

**Fix**, in `chibicc_parse.c`:

1. `union_initializer` reports `invalid initializer` if the union has no members.
2. `create_lvar_init` adds nothing for a union that has no members. Otherwise `struct { int a; union { } u; } s = {1};`, which
   c2mir accepts, crashes there.

### CC-15 P2 — An address in an integer constant expression crashes

Location: `chibicc_parse.c:1909`, `eval2`, case `ND_LABEL_VAL`; `chibicc_parse.c:1935`, `eval_rval`, case `ND_VAR`.

```lua
local i: integer = 3
C__unsafe(i) [[
 enum { A = (long)&raviX__error_code };
 i = 1;
]]
return i
-- expected: "not a compile-time constant"      compiled: crash, SIGSEGV
```

`enum { A = (long)&&x }; x: i = 1;` does the same.

**Cause.** `label` is NULL when an integer constant is required. `ND_VAR` and `ND_MEMBER` in `eval2` check for
this, but these two cases write through it.

Status: fixed. The description above refers to the code before the fix. Results are
below CC-17.

**Fix.** In `chibicc_parse.c`, report `not a compile-time constant` in both cases if `label` is NULL. The usual way to get
the offset of a member, `(long long)&((struct S *)0)->b`, has no label and still works.

### CC-16 P2 — Bit-field of an empty struct, and `aligned(0)`, raise SIGFPE

Location: `chibicc_parse.c:2707`, `struct_decl`; `chibicc_parse.c:2611`, `attribute_list`; `chibicc.h:543`.

```lua
local i: integer = 3
C__unsafe(i) [[
 struct E {};
 struct { struct E e:1; } s;
 i = 1;
]]
return i
-- expected: a compile error      compiled: crash, SIGFPE
```

```lua
local i: integer = 3
C__unsafe(i) [[
 struct __attribute__((packed, aligned(0))) { char c; } s;
 i = 1;
]]
return i
-- same as above
```

**Cause.** The first divides by the size of the bit-field's type, which is 0. The second divides by the alignment.

Status: fixed. The description above refers to the code before the fix. Results are
below CC-17.

**Fix**, in `chibicc_parse.c`:

1. `struct_members` reports `bit-field does not have an integer type`.
2. A new function, `alignment`, reads the value of `aligned` and `_Alignas`. It reports an error unless the value is a power of 2 from 1 to
   268435456 (2^28), which is the limit in GCC. The upper limit is needed because the value is multiplied by 8: `aligned(536870912)`
   becomes 0 and crashes in the same way. `_Alignas(0)` means no change in C, and is still allowed.

### CC-17 P2 — `C__new` crashes without a `C__decl`, or on an empty or incomplete struct

Location: `codegen.c:3184`, `emit_op_C__new`; `codegen.c:3163`, `get_flexible_member`.

```lua
local u = C__new("Foo", 1)
return type(u)
-- expected: "Unknown type 'Foo'"      compiled: crash, SIGSEGV
```

```lua
C__decl [[ typedef struct Bar Foo; ]]
local u = C__new("Foo", 1)
return type(u)
-- expected: a compile error      compiled: crash, SIGSEGV
```

`typedef struct { } Foo;` does the same as the second.

**Cause.** `C_declarations.buf` is NULL if the chunk has no `C__decl`, and is passed to `raviX_buffer_add_string`.
`get_flexible_member` uses the last member without checking that there is one.

Status: fixed. The description above refers to the code before the fix.

**Fix**, in `codegen.c`:

1. `emit_op_C__new` adds `C_declarations.buf` only if it is not NULL, as the other two places that use it do.
2. It reports `Incomplete type 'Foo'` if the size of the type is negative.
3. `get_flexible_member` returns NULL if there is no last member, or if it has no name. An empty struct is then accepted, as
   c2mir allows it, and the userdata has a size of 0. An unnamed last member, `char [];`, also crashed; c2mir rejects it.
4. `get_typeof` looks only for a typedef, as that is what the generated code uses. If there is only a tag, the message is
   `'Foo' is a tag, C__new needs the name of a typedef`. This has never worked, so no code is affected.

The last change also corrects the size when a tag and a different typedef have the same name. The tag was used to find the flexible array
member. For `struct Foo { int a; }; typedef struct { int n; char d[]; } Foo;`, `C__new("Foo", 100)` created 400 bytes, not 104.

### Results and tests for CC-14 to CC-17

- The programs above give the error messages described, or work if they are valid, and no longer crash.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN). Without the fixes the compiler crashes.
- No expected output of `test_codegen.lua` changes.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

**Tests.** `tests/comptests/inputs/108_embed_C_types.lua`: twenty-two snippets that must be rejected, and ten that must be accepted,
including the size of the userdata that `C__new` creates.

### CC-18 P2 — `C__decl` restrictions are not applied to arrays, or to short names

Location: `codegen.c:2669`, `analyze_C_types`; `codegen.c:2699`, `is_builtin`.

```lua
C__decl [[ typedef struct { int *p[2]; } Foo; ]]
return 1
-- expected: "Declaring pointer type is not allowed"      compiled: accepted
```

```lua
C__decl [[ typedef struct { int *p; } T; ]]
return 1
-- expected: as above      compiled: accepted (but rejected if the type is named Foo)
```

```lua
C__decl [[ int t; ]]
return 1
-- expected: "Declaring objects is not allowed"      compiled: accepted (but rejected for int zed)
```

**Cause.** `analyze_C_types` does not look at the element type of an array, so arrays of pointers and
unions pass. `is_builtin` compares only `keylen` characters, so any name that is the start of a built-in name counts as
built-in and is not checked: `T` (`TValue`), `t` (`ttisstring`), `i` (`int64_t`), `s`, `R` and so on. `walk_node` uses the same
function to allow calls.

Status: fixed. The description above refers to the code before the fix.

**Fix**, in `codegen.c`:

1. `analyze_C_types`: for `TY_ARRAY`, `ty->base` is now checked.
2. `is_builtin` also requires `builtins[i][keylen] == 0`, so the whole name must match.

`walk_node` no longer uses `is_builtin` after the fix for CC-6, so function calls are not affected by names.

This rejects existing code that relied on the gap. None of the tests or Suravi libraries do.

### Results and tests for CC-6 and CC-18

- The programs above give an error message, and no longer crash.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN). Without the fixes the compiler crashes.
- No expected output of `test_codegen.lua` changes.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

**Tests.** `tests/comptests/inputs/105_embed_C_restrictions.lua`: twenty snippets that must be rejected, with calls through pointers,
variable length arrays, short names, and arrays of pointers and unions; and code with short names, local pointers and unions, and arrays
that must still be accepted.

### CC-19 P2 — Adjacent string literals are rejected

Location: `chibicc_parse.c:2997`, `primary`.

```lua
local i: integer = 3
C__unsafe(i) [[
 const char *s = "ab" "cd";
 i = s[2];
]]
return i
-- expected: 99      compiled: error "expected ','"
```

**Cause.** Upstream joins adjacent literals in `preprocess.c`, which Ravi does not include.

Status: fixed. The description above refers to the code before the fix. Results are
below CC-23.

**Fix**, in `chibicc_tokenize.c`. `C_tokenize_buffer` now calls `join_adjacent_string_literals`, taken from upstream's
`preprocess.c`, after `convert_pp_tokens`. The function it needs, `tokenize_string_literal`, was already there, but disabled by `#if 0`. It now also
keeps the line number, for error messages.

As upstream, a string without a prefix can be joined with any other, and two different prefixes are an error.

### CC-20 P2 — An array size that uses `%` is treated as variable length

Location: `chibicc_parse.c:1954`, `is_const_expr`.

```lua
local i: integer = 3
C__unsafe(i) [[
 int a[7 % 4] = {1,2,3};
 i = a[2];
]]
return i
-- expected: 3      compiled: error "variable-sized object may not be initialized"
```

**Cause.** `ND_MOD` is missing from the list of binary operators.

Status: fixed. The description above refers to the code before the fix. Results are
below CC-29.

**Fix.** Add `ND_MOD` to the list. The same omission made `static int x[17 % 10];` crash.

### CC-21 P2 — A compound literal cannot be followed by `[ ]`, `.` or `->`

Location: `chibicc_parse.c:2820`, `postfix`.

```lua
local i: integer = 3
C__unsafe(i) [[
 i = (int[]){4,5,6}[1];
]]
return i
-- expected: 5      compiled: error "expected ';'"
```

**Cause.** The compound literal case returns at once and does not reach the loop that handles postfix operators.

Status: fixed. The description above refers to the code before the fix. Results are
below CC-23.

**Fix.** In `postfix`, assign the result to `node` and continue into the loop.

### CC-22 P3 — `static long double` with an initialiser is an internal error

Location: `chibicc_parse.c:1405`, `write_buf`.

```lua
local i: integer = 3
C__unsafe(i) [[
 static long double x = 1.0L;
 i = (int)x;
]]
return i
-- expected: 1      compiled: "internal error at .../chibicc_parse.c:1415"
```

**Cause.** `write_gvar_data` handles `float` and `double` but not `long double`, which reaches `write_buf` with size 16.

Status: fixed. The description above refers to the code before the fix. Results are
below CC-23.

**Fix.** Add a `TY_LDOUBLE` case to `write_gvar_data`. The data is not used by Ravi, so it only evaluates the expression. A value that is
not constant is reported as `not a compile-time constant`.

### CC-23 P2 — A block comment in `C__decl` makes every later `C__unsafe` fail

Location: `chibicc_tokenize.c:570`; `codegen.c:2949`, `analyze_C_code`.

```lua
C__decl [[ typedef struct { int a; } Foo; /* c */ ]]
local i: integer = 3
C__unsafe(i) [[ i = 4; ]]
return i
-- expected: 4
-- compiled: error "block comment not allowed in this mode", pointing at the C__decl text
```

The `C__decl` alone, or with only `C__new`, is accepted.

**Cause.** Block comments are rejected only when `parser.embedded_mode` is set. `analyze_C_code` sets it before parsing the
declarations again.

**Why the check exists.** According to the owner, the concern was that a comment in the user's text could affect the
generated code around it, which is also C. This does not appear to be possible: the text is tokenized before it is
emitted, and a comment that is not closed is already reported as `unclosed block comment`. A comment that is closed
ends within the user's text.

Status: fixed. The description above refers to the code before the fix.

**Fix.** Block comments are allowed. The `embedded_mode` check in `C_tokenize` was removed. The owner's concern was tested:

- A comment that is not closed is an error, in `C__decl` and in `C__unsafe`. For `C__unsafe` this relies on the check for `return` and `goto` (CC-5),
  which reads the user's text on its own. A comment therefore cannot continue into the generated code.
- `i = 4; } /* { */` is still rejected: braces in a comment do not count.
- `return` in a comment is allowed, and after a comment it is still rejected.

All `C__decl` text in a chunk is joined, so a comment that starts in one `C__decl` can end in the next one. This affects only the user's own declarations.

### Results and tests for CC-19, CC-21, CC-22 and CC-23

- The programs above give the expected results.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN), and fails without the fixes.
- No expected output of `test_codegen.lua` changes.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

**Tests.** `tests/comptests/inputs/111_embed_C_literals.lua`: twenty snippets that must be accepted, and twelve that must be rejected.

### CC-24 P3 — A trailing backslash in `C__decl` reads past the end of the buffer

Location: `chibicc_tokenize.c:812`, `convert_universal_chars`; also `string_literal_end` (291) and `read_char_literal` (378).

```lua
C__decl "typedef int Foo; \\"
return 1
-- expected: an error about the backslash
-- compiled: error "variable name omitted". ASAN with a malloc allocator: heap-buffer-overflow
```

**Cause.** After a backslash the next character is copied without checking for NUL, so copying continues past the end of the string
until another NUL is found. The other two functions skip the character after a backslash in the same way.
`C__unsafe` is not affected, because Ravi adds text after the user's code.

Status: fixed. The description above refers to the code before the fix. Results are
below CC-28.

The example no longer fails, because a newline is now added after the code (CC-2). A backslash before a newline is
removed. But the check for `return` and `goto` (CC-5) reads a copy of the text of `C__unsafe` with nothing after it, so
the fault could occur there.

**Fix**, in `chibicc_tokenize.c`. `convert_universal_chars` and `string_literal_end` skip the character after a backslash only if
it is not NUL. `read_escaped_char` reports `incomplete escape sequence` for a NUL.

### CC-25 P3 — A long error message is garbled

Location: `chibicc_tokenize.c:53`, `error_vsprintf`.

```lua
local n = "f" .. string.rep("x", 200)
return pcall(compiler.load, "C__decl [[ int " .. n .. "(void){return 1;} int " .. n .. "(void){return 1;} ]]")
-- expected message: "redefinition of fxxx..."      actual: "redefinition of (null)"
```

(Run this one with `load`, or directly with `ravi`.)

**Cause.** If the text does not fit in 128 bytes, `vsnprintf` is called again with the same `va_list`, which the first
call has already used up. This is undefined behaviour and could also crash. `error_sprintf` restarts its list correctly.

Status: fixed. The description above refers to the code before the fix. Results are
below CC-28.

**Fix.** In `error_vsprintf`, call `vsnprintf` with a copy of the list, made with `va_copy`, each time.

### CC-26 P3 — Reporting an error crashes for two constructs

Location: `chibicc_parse.c:3165`, `create_param_lvars`, caused by `func_params` (584); `chibicc_type.c:331`, `ND_EXCH`.

```lua
C__decl [[ int f(int []) { return 0; } ]]
return 1
-- expected: "parameter name omitted"      compiled: crash, SIGSEGV
```

```lua
local i: integer = 3
C__unsafe(i) [[ __builtin_atomic_exchange(1, 2); ]]
return i
-- expected: "pointer expected"      compiled: crash, SIGSEGV
```

**Cause.** `func_params` replaces an array or function parameter by a pointer type and copies `name` but not
`name_pos`. `ND_EXCH` reports the error at `node->cas_addr`, which only `ND_CAS` sets.

Status: fixed. The description above refers to the code before the fix. Results are
below CC-28.

**Fix.** In `func_params`, copy `name_pos` as well as `name`, for arrays and for functions. In `C_add_type`, report the error for
`ND_EXCH` at `node->lhs->tok`.

### CC-27 P3 — Static mutable state: data races, and growth with each compile

Location: `chibicc_tokenize.c:871` (`file_no`); `chibicc_parse.c:326` (`id`); `chibicc_parse.c:702`, `declarator`, writing to
the shared types in `chibicc_type.c`.

There is no Lua reproducer. Two threads that parse at the same time, each with its own `C_Parser`, give ThreadSanitizer reports
for all three. This matters only to programs that compile in several Lua states on different threads.

**Cause.**

- `file_no` is an index into `parser->input_files`, but it is shared by all parsers and never reset. Each parse therefore
  allocates `8 * (file_no + 2)` bytes, where `file_no` counts every buffer tokenized so far by the process. If
  another thread changes it between the `realloc` and the writes, the writes go outside the allocation.
- `declarator` stores `ty->name` and `ty->name_pos` in `C_ty_int` and the other global types. Two threads overwrite each other's
  names. After the arena is freed the pointers are left dangling; no code was found that reads them before
  they are set again.
- `id` only makes names for labels that Ravi does not use.

Status: fixed. The description above refers to the code before the fix.

**Correction.** The second item is worse than described: valid code fails to compile. The parser reads `ty->name` soon after `declarator` sets it, and by
then another thread may have replaced it. The test program has four threads, each with its own Lua state, which compile the same embedded C 15 times. In a
Release build on Linux, 23 of 40 runs failed. With ThreadSanitizer, one run crashed in `get_ident`.

**Fix.**

- `chibicc_tokenize.c`: `file_no`, `input_files` and `get_input_files` are removed. Files are numbered by `parser->file_no`, which was there but not used.
- `chibicc_parse.c`: `id` is now `unique_name_id` in `C_Parser`.
- `declarator` sets the name on a copy if the type is one of the basic types in `chibicc_type.c`, which are the only types that parsers share. The new
  function `C_is_basic` checks this. Other types must not be copied: a struct that is declared first and defined later is completed by updating
  its type, so in `typedef struct S T; struct S { int a; };` a copy would leave `T` incomplete.
- `is_function` needs no change. Its dummy type is also copied, and only the kind of the result is used.

`chibicc.h` changed, so all files that include it must be recompiled.

**Results.**

- The test program passes in all 40 runs in Release, and ThreadSanitizer has no reports for chibicc.
- In a build where the basic types are read-only, so that any write to them crashes, `test_codegen.lua` passes.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN).
- No expected output of `test_codegen.lua` changes.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

**Tests.** `tests/comptests/inputs/113_embed_C_types.lua`: ten snippets that must be accepted and five that must be rejected, for names of the basic
types, and types that are completed later. It checks that the fix breaks nothing, and also passes without it. A test for the bug itself needs
threads, which Lua code cannot create, so it is not part of the test suite.

### CC-28 P3 — Nested parentheses take exponential time, or overflow the stack

Location: `chibicc_parse.c:681`, `declarator`; `chibicc_parse.c:708`, `abstract_declarator`.

```lua
local i: integer = 3
C__unsafe(i) [[
 int ((((((((((((((((((((((((((((x))))))))))))))))))))))))))));
 i = 1;
]]
return i
-- 28 levels. expected: 1      compiled: did not finish in 10 seconds
```

**Cause.** For each `(` the inner declarator is parsed twice, first to find the matching `)` and then with the
right type, so the time doubles with each level. Separately, a very long or deeply nested expression (20,000 parentheses, or a sum of
100,000 terms) crashes in Release with a stack overflow; that crash was not localised to chibicc rather than c2mir.

Status: fixed. The description above refers to the code before the fix.

**Fix**, in `chibicc_parse.c`:

1. `declarator` and `abstract_declarator` find the matching `)` by counting parentheses, in a new function `skip_parens`, instead of
   parsing the inner declarator an extra time. No limit on the depth is needed: 28 levels take no measurable time, and 2,000 take 0.1 seconds. The
   inner declarator is still checked to end at the `)`.
2. `primary` reports `expression nesting too deep` for more than 256 nested parentheses in an expression. 20,000 overflowed the stack in
   chibicc. c2mir already has the same limit, so no code that works is affected.

A long sum overflows the stack in c2mir, not in chibicc. See "Related" below.

### Results and tests for CC-24, CC-25, CC-26 and CC-28

- The programs above work, or give the error messages described.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN). Without the fixes it does not finish.
- No expected output of `test_codegen.lua` changes.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

`chibicc.h` changed, so all files that include it must be recompiled. An incremental build on Windows did not do this, and the result crashed. The build
folder was under the Temp directory, where Visual Studio warns (MSB8029) that incremental builds may not work.

**Tests.** `tests/comptests/inputs/109_embed_C_errors2.lua`: thirteen snippets that must be accepted, and thirteen that must be rejected.

### CC-29 P2 — A cast to a pointer to a variable length array crashes when indexed

Location: `chibicc_parse.c:2360`, `new_add`; `new_sub` (2392) has the same code.

```lua
local i: integer = 3
C__unsafe(i) [[
 char *p = (char *)&i;
 i = ((char (*)[i])p)[0][0];
]]
return i
-- expected: a compile error      compiled: crash, SIGSEGV
```

This is a common way to index a matrix held in a flat buffer.

**Cause.** The size variable of a variable length array type (`vla_size`) is created only for declarations and `sizeof`, not
for casts. `new_add` uses it without checking.

Status: fixed. The description above refers to the code before the fix.

**Fix.** A new function, `vla_size_node`, returns the size variable, or reports `variable size arrays are not supported` if there is
none. This is the message of c2mir, which does not support these arrays in any case. It is used in `new_add` and `new_sub`, and
for `sizeof` of an expression, which crashed in the same way, for example `sizeof(*(char (*)[i])p)`.

A cast to a pointer to an array of constant size, such as `(char (*)[4])p`, works.

### Results and tests for CC-10, CC-13, CC-20 and CC-29

- The programs above work, or give the error messages described, and no longer crash.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN). Without the fixes the compiler crashes.
- No expected output of `test_codegen.lua` changes.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

**Tests.** `tests/comptests/inputs/110_embed_C_members.lua`: eighteen snippets that must be accepted, and seventeen that must be rejected.

## Related problems outside chibicc

These were found by the same tests, but the cause is elsewhere. Those with a GitHub issue show its number.

- **Copying a struct ends the process (#305).** P2. Fixed. See the next section.
- **c2mir also divides without checking for overflow.** `i = (-9223372036854775807LL-1) / -1;` raises SIGFPE in `c2mir.c`. This should
  be reported upstream. `i = 1/0;` is handled correctly.
- **`raviX_buffer_addc` has an off-by-one assertion (#306)** (`ravicomp/src/membuf.h:50`). Fixed. See "Fix for #306" below.
- **A `static` function declared inside embedded C crashes c2mir.** `static int f(int); r = (long long)f;` in `C__unsafe` is not
  valid C, but chibicc and c2mir both accept it. c2mir then generates a reference to nothing, and MIR's code generator crashes
  (`mir.c:2711`). Found while designing the fix for #305, which does not change it. Has no GitHub issue.
- **A long expression or deeply nested blocks overflow the stack in c2mir.** `gen` in `c2mir.c` recurses for each operator and each block, with a large
  stack frame. On Linux in Release with an 8 MB stack, a sum of 1,000 terms works and 2,000 crash; 200 nested blocks work and 1,000 crash. Should be reported
  upstream. Has no GitHub issue.
- **A local array initialised from `u"..."` or `U"..."` has wrong values.** `unsigned short a[] = u"abc"; i = a[2];` gives 0, not 99.
  `gen_initializer` in `c2mir.c` (line 12289) passes the number of characters to `gen_memcpy`, which needs the number of bytes. `static` arrays and
  pointers are correct. Should be reported upstream. Has no GitHub issue.
- **c2mir rejects or misreads some valid literals.** `static unsigned short a[] = "ab" u"cd";` is rejected, although `u"ab" "cd"` works. `"\x1" "1"` is
  joined before the escape is read, and becomes the single character `\x11`. `i = (int){4} + 5;` is rejected with `braces around scalar initializer`.
  Should be reported upstream. Has no GitHub issue.
- **ThreadSanitizer reports two more data races, outside chibicc.** Neither has a GitHub issue, and no failure was seen.
  - `init_mparams` in `src/ravi_alloc.c` sets up its parameters without a lock, as the allocator is built without `USE_LOCKS`. If two threads create the
    first allocator of the process at the same moment, `magic` can be set twice, from the clock. If the values differ, `ok_magic` later fails for the
    allocator that has the first value, and the program aborts. This needs the clock value to change within the short time between the two writes. A
    program can avoid it by creating and closing one Lua state before it starts its threads.
  - `patterns_init` in `mir/mir-gen-x86_64.c` fills in a static table each time a code generator is created. All threads write the same values.
- **A large local array crashes on Windows.** See the section below. Has no GitHub issue.
- **The `len` of a userdata is wrong in embedded C (#332).** P1. Fixed. See "The `len` of a userdata is wrong" below.

### A large local array crashes on Windows

Status: open. Found while designing the fix for CC-7, which does not change it.

Location: `mir/mir-gen-x86_64.c`, `target_make_prolog_epilog`.

```lua
local i: integer = 3
C__unsafe(i) [[
 char a[240000];
 a[0] = 4;
 i = a[0];
]]
return i
-- expected: 4      Windows: crash, access violation      Linux: 4
```

60,000 bytes work and 100,000 crash. The limit depends on how much stack the process has used before: the same function works if something
else has already used that much.

**Cause.** Windows adds stack memory one page at a time, when the guard page below the used part is touched. A
function with more than a page of local variables must therefore touch each page in order, which C compilers do by calling `__chkstk`. The code
that MIR generates subtracts the whole size from the stack pointer without touching the pages, so an access beyond the guard page fails.

**Possible fix.** Touch each page in the function's entry code on Windows. This is a change to MIR, and should also be
reported upstream. The same applies to `alloca`, but embedded C cannot use it.

### Copying a struct ends the process (#305)

Status: fixed in `src/ravi_mirjit.c`. The description below refers to the code before the fix.

Location: `src/ravi_mirjit.c`, `Lua_functions` and `mir_compile_C_module`.

```lua
C__decl [[
typedef struct { int a[10]; double d; } Big;
]]
local r: integer = 0
C__unsafe(r) [[
Big x, y; x.a[9] = 42; x.d = 1.5; y = x; r = y.a[9];
]]
print(r)
```

Expected `42`. Ravi printed `import of undefined item memcpy` and the process ended with exit code 1. `pcall` did not help.

**Cause.** There are two faults:

1. If a struct is larger than 5 bytes, c2mir compiles `y = x` to a call to `memcpy`. `char s[] = "hello"` does the same. `memcpy` is
   not in `Lua_functions`, the table `import_resolver` uses. The other function c2mir calls in this way, `memset`, is.
2. If `import_resolver` does not know a name, `MIR_link` calls MIR's error function, which calls `exit(1)`. So any
   undefined symbol ends the process, for example `extern int no_such_variable; r = no_such_variable;` in `C__unsafe`.

**Fix**, in `src/ravi_mirjit.c` only:

1. `{"memcpy", memcpy}` is added to `Lua_functions`.
2. `mir_compile_C_module` checks the imports after `c2mir_compile` succeeds and before `MIR_load_module`:

```c
/* Checks that everything the module imports is available. MIR_link() ends the process if an import
   is undefined, so this must be called before the module is loaded. */
static int check_imports(struct c2mir_options *options, MIR_module_t module) {
  int ok = 1;
  for (MIR_item_t item = DLIST_HEAD(MIR_item_t, module->items); item != NULL; item = DLIST_NEXT(MIR_item_t, item)) {
    if (item->item_type == MIR_import_item && import_resolver(item->u.import_id) == NULL) {
      fprintf(options->message_file, "undefined symbol '%s'\n", item->u.import_id);
      ok = 0;
    }
  }
  return ok;
}
```

If it fails, `mir_compile_C_module` returns `NULL`, as it does when c2mir reports an error. The caller then raises
`Failed to compile`, which `pcall` catches. The name goes to stderr, like c2mir's own messages. The module has not been
loaded, so it does not affect code compiled later.

- **Why not `MIR_set_error_func`.** This was suggested when the bug was found. The error function must not return, so it
  would have to `longjmp` out of `MIR_link`. The bad module would still be on MIR's list of modules to link, and the
  generator would be left half finished, so later compilations could fail. Checking first avoids this.
- **MIR has no inline `memcpy` to use instead.** c2mir copies up to 5 bytes with an inline loop, one byte at a time
  (`block_move` in `c2mir.c`). For anything larger it imports `memcpy` by name, and expects the program using MIR to
  supply it. It has no `__builtin_memcpy`. MIR's code generator does call `memcpy` itself, to pass large structs as arguments
  (`mir.arg_memcpy`), but it sets that address directly, so neither c2mir nor `import_resolver` sees it.
- **What is not covered.** Other MIR errors, such as running out of memory, still end the process.
- The bytecode JIT uses the same function, so it gets the same check. MIR itself is not changed.

**Results:**

- The program above prints `42`. Undefined symbols raise `Failed to compile`, and code compiled afterwards works.
- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN). Without the fix it ends the process.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

**Tests.** `tests/comptests/inputs/101_embed_C_imports.lua`: structs of eight sizes copied between locals, and copied
through userdata; arrays initialised from strings; and three snippets with undefined symbols, which must raise an error and
leave both compilers working. The bytecode JIT is turned on for that part, as the test suite turns it off.
`test_codegen.lua` cannot interpret embedded C, so it is listed in `tests.lua` with `stop = true`.

### The `len` of a userdata is wrong (#332)

Found 2026-12-27 while testing the fix for CC-2.

Status: fixed in `codegen.c`. The description below refers to the code before the fix.

Location: `codegen.c`, `emit_userdata_C_variable_load`.

```lua
C__decl [[ typedef struct { char data[]; } Bytes; ]]
local u = C__new('Bytes', 1000)
local i: integer = 0
C__unsafe(u, i) [[ i = u.len; ]]
print(i)
-- expected: 1000      compiled: 32815, for any size
```

`ravi-reference.rst` says that `len` is set for full userdata. A loop up to `u.len` therefore reads or writes past the end of a
small userdata. Strings, `integer[]` and `number[]` are not affected.

**Cause.** The generated code is `u.len = (unsigned int) sizeudata(gco2u(raviX__u))`. There are two mistakes:

1. `gco2u` expects a pointer to the userdata object, but `raviX__u` points to the Lua value on the stack that refers to it. So `len`
   is read from stack memory next to that value.
2. `sizeudata` is the size of the whole object, including its header. Correcting only the first mistake would give a `len` that
   is too large.

**Fix**, in `codegen.c`:

1. The generated code is now `u.len = (unsigned int) uvalue(raviX__u)->len`.
2. The generated code is also checked by chibicc, using the dummy declarations in `Embedded_C_header`. There `uvalue` returned
   `void *`, so `->len` would be rejected. It now returns a type that has a `len`:

```c
"typedef struct { unsigned int len; } Udata;\n"
"static Udata *uvalue(const TValue *v) { return (Udata *)0; }\n"
```

`Udata` is already a type in the real header, so a `C__decl` that declares its own `Udata` already failed to compile. It does not
need to be added to `is_builtin`, as the dummy contains no pointers.

**Results.** `len` is right for sizes from 0 to 100,000 bytes. The new
test passes on Windows (Release) and Linux (Release and Debug/ASAN), and fails without the fix. In the expected output of
`test_codegen.lua` only the line above changes, in `expected/codegen_ops.c`.
`tests/run_tests.sh` passes on Windows and Linux in Release, and `tests/comptests/test.lua` on Linux in Debug/ASAN with no
ASAN reports.

**Tests.** `tests/comptests/inputs/103_embed_C_len.lua`: the `len` of userdata of several sizes; writing to every byte of a
userdata between two others, to check that they are not changed; and the `len` of strings and arrays.

## Limitations

- `_Static_assert` is not supported; it is reported as an undeclared function.
- There is no preprocessor. This is documented.
- If a line has invalid UTF-8 before the position of another error, the message says `invalid UTF-8 sequence` instead of the real error, because
  the bytes are decoded to work out the column.
- c2mir itself rejects compound literals of scalar type, such as `&(int){7}`, and character constants with several characters.

## Not covered

Embedded C in ahead-of-time output; macOS and Windows, where `long` is 32 bits but chibicc assumes 64 (number parsing
was fixed with CC-8); 32-bit builds; failure to allocate memory, which chibicc does not check for.

### Fix for #306

```lua
compiler.load('return "' .. ('x'):rep(1022) .. '"')
-- Debug build: membuf.h:50: raviX_buffer_addc: Assertion `mb->pos < mb->capacity' failed.
```

Status: fixed. The cause below refers to the code before the fix.

**Cause.** `raviX_buffer_addc` stores the character, increments `pos`, and then checks `pos < capacity`. When a token exactly fills the lexer's
buffer, `pos` equals `capacity`, which is valid. The write is in bounds, and `save` in `lexer.c`, the only caller, grows the buffer before the next
character. The buffer starts with 1,024 bytes and doubles, so any token of 1,024 bytes or more, including its quotes, aborts. Such tokens include long
strings, comments, names and `C__unsafe` blocks. Only builds with assertions are affected.

`compiler.loadfile` of `21_matrixmul.lua` in the test suite also aborts. The test runners do not show this, because they load the file itself with
the interpreter.

**Fix.** The check is now before the write:

```c
assert(mb->pos < mb->capacity);
mb->buf[mb->pos++] = (char)c;
```

This also makes the check useful: a write past the end is now caught before it happens, not after. Release builds do not change.

**Results.**

- The new test passes on Windows (Release) and Linux (Release and Debug/ASAN). Without the fix it aborts in the Debug build. It passes in
  Release with or without the fix, as assertions are disabled there.
- `test_codegen.lua` passes in Debug/ASAN, and no expected output changes.
- `tests/run_tests.sh` passes on Windows and Linux in Release. `tests/comptests/test.lua` passes on Linux in
  Debug/ASAN with no ASAN reports.

**Tests.** `tests/comptests/inputs/112_long_tokens.lua`: strings, comments, names, numbers and `C__unsafe` blocks of each length around 1,024, 2,048 and
4,096 bytes, tokens of these lengths in error messages, and an embedded C initialiser with 2,000 values, which could not be tested before (CC-7).
