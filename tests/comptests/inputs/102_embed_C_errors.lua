-- Issue #301: mistakes in embedded C must give an error, and not crash the compiler

local function run(code)
    return assert(compiler.load(code))()
end

local function unsafe(code)
    return 'local i: integer = 3 C__unsafe(i) [==[' .. code .. ']==] return i'
end

-- CC-2: a line comment at the end of the code
assert(run(unsafe ' i = 9; // done') == 9)
assert(run(unsafe '//') == 3)
assert(run(unsafe '') == 3)
assert(run [[
    C__decl " typedef struct { int a; } Foo; // one"
    C__decl " typedef struct { int b[7]; } Bar; // two"
    local u = C__new('Foo', 1)
    local i: integer = 0
    C__unsafe(u, i) " Bar b; Foo *f = (Foo *)u.ptr; f->a = 4; i = sizeof b + f->a; // three"
    return i
]] == 32)

-- Nested blocks and numbers that are valid
assert(run(unsafe ' { { if (i) { i = 6; } } } ') == 6)
assert(run(unsafe ' i = 0x1F + 010 + 5UL + (int)1.5e1 + (int)2.5f; ') == 61)

local errors = {
    -- CC-3: a missing or extra brace
    unsafe ' if (i) { i = 4; ',
    unsafe ' for (;;) { if (i) { i = 4; ',
    unsafe ' switch (i) { case 3: { i = 5; } ',
    unsafe ' i = 4; } ',
    unsafe ' } } i = 4; { { ',
    'C__unsafe() [[ int j = 4; } ]]',
    'C__decl [[ static int f(void) { return 1; ]]',
    -- CC-4: an invalid number
    unsafe ' i = 1abc; ',
    unsafe ' i = 1.5.2; ',
    unsafe ' i = 0x; ',
    'C__decl [[ typedef struct { int a[3x]; } Foo; ]]',
}
for _, code in ipairs(errors) do
    local ok, msg = pcall(compiler.load, code)
    assert(not ok and msg:find('Failed to compile', 1, true), code)
    -- the compiler must still work
    assert(run(unsafe ' i = 7; ') == 7)
end

print 'OK'
