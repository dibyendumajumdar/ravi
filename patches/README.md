These patches are for Lua 5.3, 5.4 and 5.5.

The [5.3 patch](defer_statement_for_Lua_5_3.patch) is for Lua 5.3.6. It is made from the
`defer` commit on the `lua53` branch of https://github.com/dibyendumajumdar/lua. Apply it with
`git apply` to a checkout of the `v5.3.6` tag of https://github.com/lua/lua.

The [5.4.9 patch](defer_statement_patch_for_Lua_5_4_9.patch) is for Lua 5.4.9, the final 5.4
release. It is made from the `defer` commit on the `lua54` branch of
https://github.com/dibyendumajumdar/lua. Apply it with `git apply` to a checkout of the `v5.4.9`
tag. It is a port of the Lua 5.5.1 patch, not an update of the older 5.4 patches below, so the
semantics and compatibility notes for 5.5.1 apply to it too. It was tested in the same way as the
5.5.1 patch, on Windows x64 and Linux x64. The part of `testes/defer.lua` that needs more than
65,535 stack slots is skipped in the internal test configuration (`ltests.h`), because Lua 5.4
limits the stack to 50,000 slots there.

A Lua 5.5.1 port is also available. See
[Defer for Lua 5.5.1](README_defer_Lua_5_5.md) for application instructions,
semantics, compatibility and validation details.

The 'defer' patch adds the defer statement to Lua.

Note that in Lua 5.4 versions prior to 5.4.3 a deferred closure may be called more than once
just as the close method of a to-be-closed variable may be called more than once, when exiting the scope.

I think this is fixed in Lua 5.4.3.

For older 5.4 releases: the original patch for 5.4 is applicable to versions prior to 5.4.3.
The 5.4.3 version has a new approach to the implementation of toclose values, hence a new patch had to be created.
It seems that the 5.4.3 patch also works for 5.4.4.

## MIR patch

[mir-win64-unwind.patch](mir-win64-unwind.patch) makes `longjmp` through JIT-compiled code work on
Windows x64. See [the description](mir-win64-unwind.md). It is written against upstream MIR.

To apply it to Ravi's copy of MIR, run this from the top of the Ravi repository. It leaves out
the upstream test and build files, which Ravi's copy does not have or has changed:

```sh
git apply --directory=mir --include='mir/mir.[ch]' --include='mir/mir-gen-x86_64.c' patches/mir-win64-unwind.patch
```
