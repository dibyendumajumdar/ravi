# MIR: unwind information for generated code on Windows x64

Patch: [mir-win64-unwind.patch](mir-win64-unwind.patch)

Base: MIR 1.1.1, commit `ed184d2b76211f07093ba4e43712a0eadab7c4a9`.

```sh
git apply --check mir-win64-unwind.patch
git apply mir-win64-unwind.patch
```

## Problem

On Windows x64, `longjmp` normally does not just restore registers. It unwinds
the stack frame by frame with `RtlUnwindEx`, using unwind information that the
ABI requires for every function that is not a frameless leaf. C++ exceptions,
SEH, and debugger or crash-dump stack traces use the same information.

MIR does not provide it for generated code. When C code called from a generated
function does a `longjmp` to a frame above that function, the unwinder
misinterprets the generated frame, and the process can crash.

This affects any program that reports errors with `longjmp` from callbacks. We
found it in [Ravi](https://github.com/dibyendumajumdar/ravi), a Lua dialect that
uses MIR as its JIT: Lua errors are raised with `longjmp`, so on Windows an
error raised below JIT-compiled code could end the process.

A minimal case: MIR function `f` calls the imported C function `cb`.

```c
static jmp_buf env;
static void cb (void) { longjmp (env, 1); }
...
if (setjmp (env) == 0) f (); /* f is generated code; may crash on Windows */
```

## Solution

For each generated function that has a frame, the patch:

1. records which registers the prologue saved, and where;
2. appends an `UNWIND_INFO` and a `RUNTIME_FUNCTION` to the function's code;
3. registers them with `RtlAddFunctionTable` once the code has been published;
4. removes the registrations with `RtlDeleteFunctionTable` in `MIR_finish`,
   before the code memory is released.

No exception handler is needed. The frames only have to be unwound through.

All generator changes are under `#ifdef _WIN32`. There is no change to the
public API or to other targets.

### Frame layout change (Windows only)

With a frame pointer, unwind information can describe registers saved at most
240 bytes below `rbp`. MIR places saved registers after the stack slots, so in a
function with many spills they are out of range.

The patch puts the saved registers directly below the saved `rbp`, and the stack
slots after them:

```
  return address
  saved bp                 <- bp
  callee-saved registers   (224 bytes if the function has stack slots,
                            otherwise only what is needed)
  stack slots
  alloca areas, outgoing arguments, spill space
```

Slot offsets are used before the set of saved registers is known. If there are
stack slots, the patch therefore reserves room for all 7 integer and 10 XMM
callee-saved registers. Only the registers actually used are saved, so no
instructions are added.

Functions without a frame pointer keep their layout.

### Files

| File | Change |
|---|---|
| `mir-gen-x86_64.c` | Frame layout; building and emitting the unwind information |
| `mir.c`, `mir.h` | `_MIR_register_unwind_table`; unregistering in `code_finish` |
| `mir-tests/win64-unwind.c` | New test |
| `CMakeLists.txt`, `GNUmakefile` | Run the new test on Windows |

## Cost

- **Stack:** up to 224 more bytes per frame, only in functions that have both a
  frame pointer and stack slots.
- **Code memory:** 12 bytes for the `RUNTIME_FUNCTION`, plus typically a few
  dozen bytes of `UNWIND_INFO` per function.
- **Registration:** see the table below. For comparison, compiling a small Lua
  function with Ravi takes about 5000 us. Tables are unregistered oldest first,
  because the reverse order gets slower as their number grows.
- **Speed:** no measurable change in three CPU-bound Ravi benchmarks (seconds,
  best of two runs):

| Benchmark | Before | After |
|---|---|---|
| fannkuchen | 4.82 | 4.86 |
| matmul | 2.68 | 2.66 |
| mandelbrot | 2.27 | 2.27 |

Cost of the Windows calls, in microseconds per call (Windows 10):

| Registered functions | Register | Look up an address | Unregister, oldest first | Unregister, newest first |
|---|---|---|---|---|
| 1,000 | 2.9 | 0.08 | 2.3 | 4.6 |
| 10,000 | 2.6 | 0.14 | 2.5 | 45 |
| 50,000 | 2.6 | 0.22 | 2.4 | 207 |

## Testing

The new test generates functions with 0 to 60 integer and floating-point values
live across a call, with and without `alloca`, at `-O0` to `-O3`. It checks:

- the function result;
- that the OS unwinder restores the caller's stack pointer and all callee-saved
  registers, including XMM6-XMM15;
- `longjmp` from a callback through the generated function;
- unwinding from a memory fault inside a generated function that makes no calls.

| Configuration | Before | After |
|---|---|---|
| New test, MSVC x64 Release | fails, then crashes | passes |
| New test, MSVC x64 Debug (assertions on) | not run | passes |
| MIR CTest suite, MSVC x64 Release | 49 of 50 (new test crashes) | 50 of 50 |
| MIR CTest suite, Linux x86_64 Release | not run | 53 of 53 |
| Ravi test programs that crashed (5) | crash | none crash |
| Ravi in a host built with `/guard:cf` | crashes | passes |

Not tested: MinGW, the `GNUmakefile` target, and hardware-enforced shadow stacks
(CET).

## Limitations

- **Interpreter and lazy generation are not covered.** The machine-code stubs in
  `mir-x86_64.c` (interpreter shims, FFI calls, lazy-generation wrappers) and
  lazy basic-block generation still have no unwind information. `longjmp`
  through those frames is as unsafe as before. Code produced with
  `MIR_set_gen_interface` is covered.
- **Prologues are not described.** The information is valid once the prologue
  has finished, which is enough for calls and for faults in the function body. A
  sampling profiler that interrupts a prologue may see a wrong stack.
- **`jret` functions are skipped**, as they have no return address to unwind to.

## Points for review

- Is the fixed 224-byte area acceptable? The alternative is to fix up slot
  offsets after register allocation, which is a larger change.
- Each function is registered separately. One `RtlInstallFunctionTableCallback`
  per code region would also work, with lookups of about 0.04 us in a simple
  test, but it needs larger code regions and a sorted list of functions to
  search. The costs above did not seem to justify that.
