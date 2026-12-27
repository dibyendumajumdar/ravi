-- Issue #301, CC-24, CC-25, CC-26 and CC-28: backslashes at the end of the code, long messages, and nested parentheses

local function unsafe(code)
    return 'local i: integer = 3 C__unsafe(i) [==[' .. code .. ']==] return i'
end

local function decl(code)
    return 'C__decl [==[' .. code .. ']==] return 1'
end

local function nested(n, middle)
    return ('('):rep(n) .. middle .. (')'):rep(n)
end

local accepted = {
    -- CC-24: escapes
    { 92, unsafe [[i = '\\';]] },
    { 10, unsafe [[i = '\n';]] },
    { 34, unsafe [[i = "a\"b"[1];]] },
    { 1, unsafe 'i = 1; \\' },
    -- CC-28: declarators in parentheses
    { 5, unsafe('int ' .. nested(40, 'x') .. '; x = 5; i = x;') },
    { 8, unsafe('i = sizeof(int ' .. nested(40, '*') .. ');') },
    { 5, unsafe('int x = 5; i = ' .. nested(200, 'x') .. ';') },
    { 3, unsafe 'int (x)[3] = {1, 2, 3}; i = x[2];' },
    { 1, unsafe 'int (*a[2])(int (*)(int), int) = {0}; i = a[1] == 0;' },
    { 12, unsafe 'int (*(*f)(int))[3] = 0; i = f == 0 ? sizeof(int (*)[3]) + 4 : 0;' },
    -- CC-9: a struct defined inside another declaration is not a redefinition
    { 16, unsafe 'int a[sizeof(struct A { int x; })]; i = sizeof a;' },
    { 1, unsafe 'int (*fp)(struct A { int x; } *) = 0; i = fp == 0;' },
    { 4, unsafe 'int a[] = { sizeof(struct A { int x; }), 2 }; i = a[0];' },
}
for _, test in ipairs(accepted) do
    assert(compiler.load(test[2])() == test[1], test[2])
end

local name = 'f' .. ('x'):rep(200)
local rejected = {
    -- CC-24
    unsafe [[i = '\]],
    unsafe [[i = "abc\]],
    decl [[typedef int Foo; "abc\]],
    -- CC-25: a message that is longer than 128 characters
    decl('int ' .. name .. '(void){return 1;} int ' .. name .. '(void){return 1;}'),
    -- CC-26
    decl 'int f(int []) { return 0; }',
    decl 'int f(int (*)(int), int [3]) { return 0; }',
    unsafe '__builtin_atomic_exchange(1, 2);',
    unsafe '__builtin_compare_and_swap(1, 2, 3);',
    -- CC-28
    unsafe 'int (x; i = 1;',
    unsafe 'int (x 5); i = 1;',
    unsafe 'i = sizeof(int (*(; ',
    unsafe('int x = 5; i = ' .. nested(400, 'x') .. ';'),
    -- CC-9
    unsafe 'struct A { int x; }; struct A { int x; }; i = 1;',
}
for _, code in ipairs(rejected) do
    local ok, msg = pcall(compiler.load, code)
    assert(not ok and msg:find('Failed to compile', 1, true), code)
end

print 'OK'
