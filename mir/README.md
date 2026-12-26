This is a private copy of the [MIR](https://github.com/vnmakarov/mir) project for use by Ravi. The code will be occasionally refreshed from the upstream
project. Following changes have been made:

* A CMake build script added to create a library
* Unused files / tests have been removed to avoid clutter
* Unwind information is generated for JIT code on Windows x64, see [the patch description](../patches/mir-win64-unwind.md).
  Reapply this patch after a refresh, unless upstream has accepted it

Last update: 24th Dec 2026, from upstream commit `ed184d2b` (version 1.1.1)
