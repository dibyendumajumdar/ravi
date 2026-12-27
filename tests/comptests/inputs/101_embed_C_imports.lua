-- Issue #305: c2mir turns some struct copies and array initializers into calls to memcpy,
-- which was not available. This, or any other undefined symbol, ended the process.

local function run(code)
    return assert(compiler.load(code))()
end

-- Copy structs of various sizes
for _, n in ipairs { 1, 2, 3, 4, 8, 16, 100, 1000 } do
    local result = run([[
        C__decl [=[
            typedef struct { int a[]] .. n .. [[]; double d; } S]] .. n .. [[;
        ]=]
        local sum: integer = 0
        local d: number = 0.0
        C__unsafe(sum, d) [=[
            S]] .. n .. [[ x, y;
            for (int i = 0; i < ]] .. n .. [[; i++) { x.a[i] = i + 1; y.a[i] = 0; }
            x.d = 1.5;
            y = x;
            x.a[0] = 99;
            for (int i = 0; i < ]] .. n .. [[; i++) sum += y.a[i];
            d = y.d;
        ]=]
        return sum + d
    ]])
    assert(result == n * (n + 1) // 2 + 1.5)
end

-- Copy a struct into and out of userdata
assert(run [[
    C__decl [=[
        typedef struct { long long v[8]; } Vec8;
    ]=]
    local u, v = C__new('Vec8', 1), C__new('Vec8', 1)
    local r: integer = 0
    C__unsafe(u, v, r) [=[
        Vec8 t;
        for (int i = 0; i < 8; i++) t.v[i] = i * 10;
        *(Vec8 *)u.ptr = t;
        *(Vec8 *)v.ptr = *(Vec8 *)u.ptr;
        r = ((Vec8 *)v.ptr)->v[7];
    ]=]
    return r
]] == 70)

-- Initialize an array from a string
assert(run [[
    local r: integer = 0
    C__unsafe(r) [=[
        char s[] = "hello";
        char t[20] = "a longer string";
        r = s[4] * 1000 + t[14] + t[19];
    ]=]
    return r
]] == 111 * 1000 + 103)

-- An undefined symbol must be reported as an error
local jit_enabled = ravi.jit()
ravi.jit(true) -- ravi.compile() needs this
local undefined = {
    'extern int no_such_variable; r = no_such_variable;',
    'int no_such_function(int); r = (long long)no_such_function;',
    'extern int no_such_variable1; extern double no_such_variable2; r = no_such_variable1 + no_such_variable2;',
}
for _, code in ipairs(undefined) do
    local ok, msg = pcall(compiler.load, 'local r: integer = 0 C__unsafe(r) [[ ' .. code .. ' ]] return r')
    assert(not ok and msg:find('Failed to compile', 1, true))
    -- both compilers must still work
    assert(run 'local x: integer = 20 return x + 1' == 21)
    local f = load 'local n = 0 for i = 1, 10 do n = n + i end return n'
    assert(ravi.compile(f) and f() == 55)
end
ravi.jit(jit_enabled)

print 'OK'
