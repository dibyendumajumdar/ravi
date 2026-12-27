-- Issue #301, CC-8, CC-9, CC-11 and CC-12: invalid C code must give an error, and not crash the compiler

local function unsafe(code)
    return 'local i: integer = 3 C__unsafe(i) [==[\n' .. code .. '\n]==] return i'
end

local function decl(code)
    return 'C__decl [==[\n' .. code .. '\n]==] return 1'
end

local accepted = {
    -- CC-8: division in constant expressions
    { -3, unsafe 'enum { A = -7 / 2 }; i = A;' },
    { -1, unsafe 'enum { A = -7 % 3 }; i = A;' },
    { 8, unsafe 'enum { A = -8 / -1, B = -8 % -1 }; i = A + B;' },
    { 5, unsafe 'enum { A = 4294967295u / 858993459u }; i = A;' },
    { 7, unsafe 'int a[8589934592LL / 4294967296LL] = { [1] = 7 }; i = a[1];' },
    -- CC-9: a struct may contain pointers to itself, and other structs
    { 3, unsafe 'struct N { int v; struct N *next; struct N *k[2]; }; struct N a = {1}, b = {2, &a}; i = b.v + b.next->v;' },
    { 5, unsafe 'struct B; struct A { struct B *b; }; struct B { int x; struct A a; }; struct B b = {5}; struct A a = {&b}; i = a.b->x;' },
    { 6, unsafe 'struct A { int x; } a = {1}; { struct A { int y; struct { int z; }; } b = {2, {3}}; i = a.x + b.y + b.z; }' },
    { 1, decl 'struct A; struct A { int x; }; typedef struct { struct A a; struct A b[2]; char c[]; } T;' },
    -- CC-11: subtraction
    { 3, unsafe 'int a[5]; int *p = a + 4, *q = a; p -= 1; i = p - q;' },
    -- CC-12: designators
    { 11, unsafe 'int a[3] = {[0] = 5, [2] = 6}; i = a[0] + a[1] + a[2];' },
}
for _, test in ipairs(accepted) do
    assert(compiler.load(test[2])() == test[1], test[2])
end

local rejected = {
    -- CC-8
    unsafe 'int a[1/0]; i = 4;',
    unsafe 'int a[2][3/(1-1)]; i = 1;',
    unsafe 'int a[1u/0u]; i = 1;',
    unsafe 'enum { A = 1%0 }; i = A;',
    unsafe 'switch (i) { case 1/0: i = 4; }',
    unsafe 'struct { int a : 4/0; } s; i = 1;',
    unsafe 'static int x = 5/0; i = x;',
    unsafe 'int a[(-9223372036854775807LL-1)/-1]; i = 1;',
    unsafe 'enum { A = (-9223372036854775807LL-1)%-1 }; i = A;',
    decl 'typedef struct { int a[4/0]; } Foo;',
    -- CC-9
    unsafe 'struct A { int x; struct A; } a; i = a.y;',
    unsafe 'struct A { int x; struct A a; } a; i = a.x;',
    unsafe 'struct A { int x; struct A a[2]; } a; i = a.x;',
    unsafe 'struct A { int x; struct A a[]; }; struct A *p = 0; i = p != 0;',
    unsafe 'struct A { struct B { struct A a; } b; } a; i = 1;',
    unsafe 'union U { int x; union U u; } a; i = a.x;',
    unsafe 'typedef struct A A; struct A { int x; A a; }; A a; i = a.x;',
    unsafe 'struct A { int x; }; struct A { struct A a; } a; i = a.a.x;',
    unsafe 'struct A { int x; }; struct A { struct A a; } a = {0}; i = 1;',
    decl 'struct A { int x; struct A a; };',
    decl 'struct A { int x; }; struct A { struct A a; };',
    -- CC-11
    unsafe 'char *p = 0; i = i - p;',
    unsafe 'char *p = 0; i -= p;',
    unsafe 'char *p = 0; i = 1.5 - p;',
    unsafe 'struct { int a; } s; i = s - 1;',
    -- CC-12
    unsafe 'int a[3] = {[-1] = 5}; i = a[0];',
    unsafe 'int a[] = {[-1] = 5}; i = 1;',
    unsafe 'int a[2][3] = {[1][-2] = 5}; i = 1;',
    unsafe 'int a[3] = {[-2 ... 1] = 5}; i = 1;',
    unsafe 'struct { int a[3]; } s = { .a[-1] = 5 }; i = 1;',
}
for _, code in ipairs(rejected) do
    local ok, msg = pcall(compiler.load, code)
    assert(not ok and msg:find('Failed to compile', 1, true), code)
end

print 'OK'
