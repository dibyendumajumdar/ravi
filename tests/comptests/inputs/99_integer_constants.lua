-- Bug-3 in readthedocs/BYTECODE_JIT_ISSUES.md: integer constants must keep their value
-- and be signed in compiled code.

local compiler = require('compiler')

local constants = {
    '0', '1', '-1',
    '2147483646', '2147483647', '2147483648', '2147483649',
    '-2147483647', '-2147483648', '-2147483649',
    '4294967294', '4294967295', '4294967296', '4294967297',
    '-4294967294', '-4294967295', '-4294967296', '-4294967297',
    -- in hexadecimal because the compiler reads these as floats when they are in decimal
    '0x7ffffffffffffffe', '0x7fffffffffffffff',
    '-0x7ffffffffffffffe', '-0x7fffffffffffffff',
    -- the smallest integer has no literal, so it is a constant expression
    '-0x7fffffffffffffff-1',
}

-- K is replaced by the constant. v holds the same value, but not as a constant.
-- Each expression must be true.
local prologue = [[
return function(v)
local iv: integer = v
local five: integer = 5
]]

local checks = {
    -- assignment
    'local a = K return a == v and math.type(a) == "integer"',
    'local a: integer = K return a == iv',
    'return tostring(K) == tostring(v)',
    'local function f() return K end return f() == v',
    -- comparison
    'return v == K and K == v and not (v ~= K)',
    'return iv == K and K == iv',
    'return iv <= K and K <= iv and iv >= K',
    'return not (iv < K) and not (K < iv) and not (iv > K)',
    'local x: integer = five local y: integer = v return (x < K) == (x < y)',
    'local x: integer = five local y: integer = v return (x > K) == (x > y)',
    'local x: integer = five local y: integer = v return (x <= K) == (x <= y)',
    'local x: integer = five local y: integer = v return (K <= x) == (y <= x)',
    'if five < K then return five < iv else return not (five < iv) end',
    -- arithmetic
    'local r: integer = five + K return r == five + iv',
    'local r: integer = five - K return r == five - iv',
    'local r: integer = K - five return r == iv - five',
    'local r: integer = five * K return r == five * iv',
    'local r: integer = K + five return r == iv + five',
    'return v + K == v + v and v - K == 0',
    -- bitwise
    'return (five & K) == (five & iv) and (five | K) == (five | iv)',
    'return (iv ~ K) == 0',
    -- tables and arrays
    'local t = {[K] = 7} return t[v] == 7',
    'local t = {} t[K] = 8 return t[v] == 8 and t[K] == 8',
    'local t = {K, K} return t[1] == v and t[2] == v',
    'local a: integer[] = {K} return a[1] == v',
    'local a: integer[] = {0} a[1] = K return a[1] == v',
    'local a: number[] = {0.0} a[1] = K return a[1] == v + 0.0',
    'local t: table = {} t.x = K return t.x == v',
}

for _, k in ipairs(constants) do
    -- evaluated at run time so that the expected value is not a constant in compiled code
    local value = k:find('%w%-1$') and math.mininteger or tonumber(k)
    assert(math.type(value) == 'integer', k)
    for _, code in ipairs(checks) do
        code = code:gsub('%f[%w]K%f[%W]', '(' .. k .. ')')
        local f = assert(compiler.load(prologue .. code .. ' end'), code)
        assert(f()(value) == true, 'wrong result: ' .. code)
    end
end

print '99 Ok'
