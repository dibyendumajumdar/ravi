-- Issue #304, CC-27: names of declarations must not be stored in the types shared by all parsers,
-- and types that are completed after they are used must not be copied

local function unsafe(code)
    return 'local i: integer = 3 C__unsafe(i) [==[' .. code .. ']==] return i'
end

local accepted = {
    { 30, unsafe 'struct S; typedef struct S T; struct S { int a, b; }; T t = {10, 20}; i = t.a + t.b;' },
    { 16, unsafe 'typedef struct S T; struct S { int a; double b; }; i = sizeof(T);' },
    { 7, unsafe 'struct S; typedef struct S *P; struct S { int a; P next; }; struct S t = {7, &t}; P p = &t; i = p->next->a;' },
    { 8, unsafe 'typedef union U T; union U { int a; double b; }; T t; i = sizeof t;' },
    { 6, unsafe 'typedef int I; I a = 1, *b = &a, c[2] = {2, 3}; i = a + *b + c[0] + c[1] - 1;' },
    { 5, unsafe 'int a = 1; unsigned b = 1; char c = 1; double d = 1; _Bool e = 9; i = a + b + c + d + e;' },
    { 4, unsafe 'typedef int A, B; typedef A C; C x = 4; B y = x; i = y;' },
    { 3, unsafe 'enum E { X = 3 } e = X, f = e; i = f;' },
    { 9, unsafe 'int f(int, double x); int a = 9; i = a;' },
    { 12, 'C__decl [==[typedef struct S T; typedef int I; struct S { I a; I b; };]==] ' .. unsafe 'T t = {12, 0}; i = t.a;' },
}
for _, test in ipairs(accepted) do
    assert(compiler.load(test[2])() == test[1], test[2])
end

local rejected = {
    unsafe 'int; int *; i = 1;',
    unsafe 'typedef int; i = 1;',
    unsafe 'void x; i = 1;',
    unsafe 'typedef void V; V x; i = 1;',
    unsafe 'typedef struct S T; T t; i = 1;',
}
for _, code in ipairs(rejected) do
    local ok, msg = pcall(compiler.load, code)
    assert(not ok and msg:find('Failed to compile', 1, true), code)
end

print 'OK'
