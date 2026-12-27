-- Issue #303, CC-7: large array initializers must not overflow the compiler's stack

local function compile(code)
    return assert(compiler.load('local i: integer = 3 C__unsafe(i) [==[\n' .. code .. '\n]==] return i'))
end

local function check(expected, code)
    assert(compile(code)() == expected, code)
end

-- Values
check(100, 'int a[] = {' .. ('1,'):rep(100) .. '}; i = 0; for (int k = 0; k < 100; k++) i += a[k];')
check(0, 'int a[1000] = {0}; for (int k = 0; k < 1000; k++) i += a[k]; i -= 3;')
check(12, 'int a[1000] = { [999] = 7, [5] = 2 }; for (int k = 0; k < 1000; k++) i += a[k];')
check(6, 'int a[] = { 1, 2, 3 }; i = a[0] + a[1] + a[2];')
check(9, 'int a[20][30] = { { 4 }, [19] = { [29] = 5 } }; i = a[19][29] + a[0][0];')
check(8, 'struct { int x, y; double d[2]; } a[50] = { [49] = { .y = 3, .d = { 0, 5 } } }; i = a[49].y + a[49].d[1] + a[0].x;')
check(5, 'struct { struct { int p; } in; int q; } a = { .q = 5 }; i = a.q + a.in.p;')
check(104, 'char s[10] = "ah"; i = s[1] + s[9];')
check(4, 'union { int a; double b; } u[3] = { [2] = { 4 } }; i = u[2].a + u[0].a;')
check(3, 'struct { int a, b; } s = {0}; i += s.a + s.b;')

-- Large arrays. These are only compiled, as they need a lot of stack when run.
compile 'char a[1000000] = {0}; i = a[5];'
compile 'int a[500000] = { [499999] = 7 }; i = a[5];'
compile 'struct { int x, y; } a[300000] = {0}; i = a[5].y;'
compile 'int a[1000][500] = { [999] = { [499] = 5 } }; i = a[1][1];'

-- Errors must still be found
local ok, msg = pcall(compile, 'int x; int a[2] = { 1, *x };')
assert(not ok and msg:find('Failed to compile', 1, true))

print 'OK'
