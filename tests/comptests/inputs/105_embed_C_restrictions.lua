-- Issues #301, CC-6 and #302, CC-18: what is not allowed in embedded C must give an error,
-- whatever names are used, and must not crash the compiler

local function unsafe(code)
    return 'local i: integer = 3 C__unsafe(i) [==[\n' .. code .. '\n]==] return i'
end

local function decl(code)
    return 'C__decl [==[\n' .. code .. '\n]==] return 1'
end

-- These are allowed
local accepted = {
    -- short names, some of which are the start of a name that Ravi uses
    { 6, unsafe 'int f = 1, s = 2, t = 3; int T = f + s + t; i = T;' },
    -- pointers and unions are only restricted in C__decl
    { 4, unsafe 'int x = 4; int *p = &x; union { int a; float b; } q; q.a = *p; i = q.a;' },
    { 1, decl 'typedef struct { int a[3]; double m[2][2]; char d[]; } T; typedef int R3[3]; enum E { A, B }; struct s { int x; };' },
}
for _, test in ipairs(accepted) do
    assert(compiler.load(test[2])() == test[1], test[2])
end

local rejected = {
    -- CC-6: calls through a pointer
    unsafe 'int (*fp)(int) = 0; if (0) i = fp(1);',
    unsafe 'int (*fp)(int) = 0; if (0) i = (*fp)(1);',
    unsafe 'const TValue *v = 0; lua_Integer (*fp)(const TValue *) = ivalue; if (0) i = fp(v);',
    unsafe 'int *p = alloca(16); i = p != 0;',
    -- CC-6: variable length arrays
    unsafe 'int a[i]; a[0] = 4; i = a[0];',
    unsafe 'int a[2][i]; i = sizeof a;',
    unsafe 'typedef int A[i]; A a; i = 1;',
    -- a call that is not in the parsed code, as the initializer is replaced
    unsafe 'int lua_absindex(void *, int); int a[1] = { [0] = lua_absindex(0, 5), [0] = 2 }; i = a[0];',
    unsafe 'int lua_absindex(void *, int); i = sizeof(lua_absindex(0, 5));',
    -- CC-18: calls to functions with short names
    unsafe 'int f(int); i = f(1);',
    unsafe 'typedef struct { int a; } S; S s(void); i = s().a;',
    -- CC-18: arrays of pointers and unions
    decl 'typedef struct { int *p[2]; } Foo;',
    decl 'typedef struct { struct { char *q[2][3]; } in[4]; } Foo;',
    decl 'typedef struct { union { int a; float b; } u[2]; } Foo;',
    decl 'typedef struct { int (*callback[2])(int); } Foo;',
    decl 'typedef int *P[3];',
    -- CC-18: declarations with short names
    decl 'typedef struct { int *p; } T;',
    decl 'struct s { int *p; };',
    decl 'int t;',
    decl 'int f(int);',
}
for _, code in ipairs(rejected) do
    local ok, msg = pcall(compiler.load, code)
    assert(not ok and msg:find('Failed to compile', 1, true), code)
end

print 'OK'
