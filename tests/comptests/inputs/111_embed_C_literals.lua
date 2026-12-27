-- Issue #303, CC-19, CC-21, CC-22 and CC-23: adjacent strings, compound literals, static long double, and block comments

local function unsafe(code)
    return 'local i: integer = 3 C__unsafe(i) [==[' .. code .. ']==] return i'
end

local function decl(code, unsafe_code)
    return 'C__decl [==[' .. code .. ']==] ' .. unsafe(unsafe_code)
end

local accepted = {
    -- CC-19
    { 99, unsafe 'const char *s = "ab" "cd"; i = s[2];' },
    { 701, unsafe 'char a[] = "ab" "cd"\n "e" ""; i = sizeof a * 100 + a[4];' },
    { 98, unsafe 'i = "a" "" "" "b"[1];' },
    { 9899, unsafe 'char *a[] = {"a" "b", "c"}; i = a[0][1] * 100 + a[1][0];' },
    { 98, unsafe 'const char *s = u8"a" "b"; i = s[1];' },
    { 130, unsafe 'static unsigned a[] = U"ab" "cd" "ef"; i = a[5] + sizeof a;' },
    -- CC-21
    { 5, unsafe 'i = (int[]){4,5,6}[1];' },
    { 6, unsafe 'i = (struct A { int x, y; }){5, 6}.y;' },
    { 6, unsafe 'struct A { int x[2]; }; i = (struct A){{5, 6}}.x[1];' },
    { 3, unsafe 'struct A { int x; } a = {3}, *p = &a; i = (struct A *[]){p}[0]->x;' },
    { 2, unsafe 'int *p = (int[]){1,2,3} + 1; i = *p;' },
    -- CC-22
    { 1, unsafe 'static long double x = 1.0L; i = (int)x;' },
    { 28, unsafe 'static struct { int a; long double x[2]; } s = {1, {2.5L, 3}}; i = (int)(s.x[0] * 10) + (int)s.x[1];' },
    -- CC-23
    { 4, decl('typedef struct { int a; } Foo; /* c */', 'i = 4;') },
    { 4, decl('/* a */ typedef int /* } */ T; //* b', 'T t = 4; i = t;') },
    { 4, unsafe 'i = 4; /* c */' },
    { 6, unsafe '/* a } return goto f() */ i = 5; /**/ /* two\n lines */ i++;' },
    { 5, unsafe 'i = 4; // /* c\n i++; /* // */' },
    { 6, unsafe 'i = /* */ 6 /* x */; /*/ i = 9; /*/' },
    { 47, unsafe 'char *s = "/* no */"; i = s[0];' },
}
for _, test in ipairs(accepted) do
    assert(compiler.load(test[2])() == test[1], test[2])
end

local rejected = {
    -- CC-19
    unsafe 'static unsigned a[] = u"a" U"b"; i = 1;',
    unsafe 'const char *s = "ab"\n "cd"; i = x;',
    -- CC-21
    unsafe 'i = (struct A { int x; }){5}.y;',
    -- CC-22
    unsafe 'static long double x = i; i = 1;',
    -- CC-23: a comment must not affect the code that Ravi generates, or hide what is not allowed
    unsafe 'i = 4; /* c',
    unsafe 'i = 4; /*/',
    unsafe 'i = 4; */',
    unsafe 'i = 4; } /* { */',
    unsafe 'i = 4; /* c */ return;',
    decl('typedef int T; /* c', 'i = 4;'),
    decl('typedef int T; /* c', 'i = 4; /* d */'),
    decl('/* int *p; */ int z;', 'i = 4;'),
}
for _, code in ipairs(rejected) do
    local ok, msg = pcall(compiler.load, code)
    assert(not ok and msg:find('Failed to compile', 1, true), code)
end

print 'OK'
