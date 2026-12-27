-- Issue #301, CC-14, CC-15, CC-16 and CC-17: empty and incomplete types, addresses in constants, and alignment
-- must not crash the compiler

local function unsafe(code)
    return 'local i: integer = 3 C__unsafe(i) [==[\n' .. code .. '\n]==] return i'
end

-- Returns the size in bytes of the userdata, as C__new('Foo', n) creates it
local function new(declarations, n)
    return (declarations and 'C__decl [==[\n' .. declarations .. '\n]==]\n' or '') ..
        'local u = C__new("Foo", ' .. n .. ') local i: integer = -1 C__unsafe(u, i) [==[ i = u.len; ]==] return i'
end

local accepted = {
    -- CC-14
    { 1, unsafe 'struct { int a; union { } u; } s = {1}; i = s.a;' },
    { 7, unsafe 'union { int a; char b; } u = {7}; i = u.a;' },
    -- CC-15
    { 6, unsafe 'struct S { int a; int b; }; enum { A = (long long)&((struct S *)0)->b }; static int g = 2; static int *p = &g; i = A + *p;' },
    -- CC-16
    { 1006, unsafe 'enum E { X }; struct { unsigned a : 3; _Bool b : 1; long long c : 40; enum E e : 2; } s = {5, 1, 1000}; i = s.a + s.b + s.c;' },
    -- CC-17
    { 12, new('typedef struct Bar Foo; struct Bar { int a; };', 3) },
    { 0, new('typedef struct { } Foo;', 1) },
    { 104, new('typedef struct { int n; char d[]; } Foo;', 100) },
    { 104, new('typedef struct Foo { int n; char d[]; } Foo;', 100) },
    -- the typedef is used, and not the tag
    { 104, new('struct Foo { int a; }; typedef struct { int n; char d[]; } Foo;', 100) },
    { 4, new('struct Foo { int n; char d[]; }; typedef struct { int a; } Foo;', 1) },
}
for _, test in ipairs(accepted) do
    assert(compiler.load(test[2])() == test[1], test[2])
end

local rejected = {
    -- CC-14
    unsafe 'union V v = {1}; i = 1;',
    unsafe 'union { } u = {1}; i = 1;',
    unsafe 'union { } u[2] = {1, 2}; i = 1;',
    unsafe 'static union { } u = {1}; i = 1;',
    unsafe 'struct { int a; union { } u; } s = {1, 2}; i = s.a;',
    -- CC-15
    unsafe 'enum { A = (long)&raviX__error_code }; i = 1;',
    unsafe 'enum { A = (long)&&x }; x: i = 1;',
    unsafe 'static struct { int a; } g; enum { A = 1 + (long)&g.a }; i = 1;',
    unsafe 'switch (i) { case (long)&raviX__error_code: i = 1; }',
    -- CC-16
    unsafe 'struct E {}; struct { struct E e:1; } s; i = 1;',
    unsafe 'struct { int a[0] : 1; } s; i = 1;',
    unsafe 'struct { double a : 3; } s; i = 1;',
    unsafe 'struct __attribute__((packed, aligned(0))) { char c; } s; i = 1;',
    unsafe 'struct __attribute__((aligned(536870912))) { char c; } s; i = 1;',
    unsafe 'struct { _Alignas(536870912) char c; } s; i = 1;',
    unsafe 'struct { _Alignas(3) char c; } s; i = 1;',
    -- CC-17
    new(nil, 1),
    new('typedef int Bar;', 1),
    new('typedef struct Bar Foo;', 1),
    new('typedef int Foo[];', 1),
    new('typedef struct { int a; char []; } Foo;', 1),
    new('struct Foo { int a; };', 1),
}
for _, code in ipairs(rejected) do
    local ok, msg = pcall(compiler.load, code)
    assert(not ok and msg:find('Failed to compile', 1, true), code)
end

print 'OK'
