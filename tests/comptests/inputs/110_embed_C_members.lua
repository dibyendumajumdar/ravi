-- Issue #303, CC-10, CC-13, CC-20 and CC-29: unnamed bit-fields, strings in arrays, % in array sizes, and
-- pointers to variable length arrays

local function unsafe(code)
    return 'local i: integer = 3 C__unsafe(i) [==[\n' .. code .. '\n]==] return i'
end

local is_windows = package.config:sub(1, 1) == '\\'
local wchar = is_windows and 'unsigned short' or 'unsigned'

local accepted = {
    -- CC-10: access to members
    { 5, unsafe 'struct { int a; int :3; int b; } s; s.b = 5; i = s.b;' },
    { 6, unsafe 'struct { int a; int :0; int b; } *p, s = {1, 6}; p = &s; i = p->b;' },
    { 9, unsafe 'struct { int :3; struct { int :2; int q; }; } s; s.q = 9; i = s.q;' },
    -- CC-10: unnamed bit-fields are not initialized
    { 6, unsafe 'struct { int a; int :3; struct { int x, y; } p; } s = {1, {2, 3}}; i = s.a + s.p.x + s.p.y;' },
    { 34, unsafe 'struct { int a; int :3; struct { int x, y; } p; int z; } s = {1, 2, 3, 4}; i = s.p.y * 10 + s.z;' },
    { 45, unsafe 'struct { int a; int :3; int b; } s = {.a = 4, 5}; i = s.a * 10 + s.b;' },
    { 34, unsafe 'struct { int a; int :3; int b; } s[2] = {1, 2, 3, 4}; i = s[1].a * 10 + s[1].b;' },
    { 7, unsafe 'union { int :3; int a; } u = {7}; i = u.a;' },
    -- CC-10: a member of an unnamed union
    { 21, unsafe 'struct { union { int a; float f; }; int c; } s = {.c = 1, .a = 2}; i = s.a * 10 + s.c;' },
    -- CC-13
    { 346, unsafe 'char a[] = "abc"; unsigned char b[2] = "xy"; signed char c[10] = "z"; i = a[2] + b[1] + c[0] + sizeof a;' },
    { 100, unsafe 'char a[2][3] = {"ab", "cd"}; i = a[1][1];' },
    { 99, unsafe 'struct { char s[4]; int n; } a[2] = {{"ab", 1}, {"cd", 2}}; i = a[1].s[0];' },
    { 99, unsafe 'static unsigned short a[] = u"abc"; i = a[2];' },
    { 99, unsafe 'static unsigned a[] = U"abc"; i = a[2];' },
    { 99, unsafe('static ' .. wchar .. ' a[] = L"abc"; i = a[2];') },
    -- CC-20
    { 3, unsafe 'int a[7 % 4] = {1,2,3}; i = a[2];' },
    { 28, unsafe 'static int x[17 % 10]; i = sizeof x;' },
    -- CC-29: the size is a constant
    { 6, unsafe 'char b[12]; char (*p)[4] = (char (*)[4])b; p[1][2] = 6; i = ((char (*)[4])b)[1][2];' },
}
for _, test in ipairs(accepted) do
    assert(compiler.load(test[2])() == test[1], test[2])
end

local rejected = {
    -- CC-10
    unsafe 'struct { int :3; int a; } s; i = s.zz;',
    unsafe 'struct { int :3; int a; } s = {.zz = 1}; i = 1;',
    unsafe 'union { int :3; } u = {1}; i = 1;',
    -- CC-13
    unsafe 'int a[] = "abcdefghijklmnopqrstuvwxyz"; i = a[0];',
    unsafe 'short a[4] = "abc"; i = a[0];',
    unsafe 'float a[] = "abc"; i = a[0];',
    unsafe 'char a[] = u"abc"; i = 1;',
    unsafe 'char *a[] = "abc"; i = 1;',
    unsafe 'char a[2][3] = "ab"; i = 1;',
    unsafe 'struct { char c; } a[2] = "a"; i = 1;',
    -- CC-20
    unsafe 'int a[7 % 0]; i = 1;',
    unsafe 'int a[i % 2]; i = 1;',
    -- CC-29
    unsafe 'char *p = (char *)&i; i = ((char (*)[i])p)[0][0];',
    unsafe 'char *p = (char *)&i; i = *(*((char (*)[i])p - 1));',
    unsafe 'char *p = (char *)&i; i = sizeof(*(char (*)[i])p);',
    unsafe 'static int (*p)[i]; i = p[1] == 0;',
    unsafe 'struct { int a[i]; } s; i = sizeof(s.a);',
}
for _, code in ipairs(rejected) do
    local ok, msg = pcall(compiler.load, code)
    assert(not ok and msg:find('Failed to compile', 1, true), code)
end

print 'OK'
