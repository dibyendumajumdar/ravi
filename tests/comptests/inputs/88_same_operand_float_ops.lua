-- A float operation with the same variable as both operands, whose result is
-- stored in a table, made the MIR code generator write past the end of an array
-- and abort the process at -O2 and above.
-- See Bug-23 in readthedocs/COMPILER_ISSUES.md

local function check(got, expected, what)
    assert(math.type(got) == 'float', what .. ': expected a float, got ' .. tostring(math.type(got)))
    assert(got == expected, what .. ': expected ' .. tostring(expected) .. ' got ' .. tostring(got))
end

local function mul() local z = 3.0 local t = {} t[1] = z * z return t[1] end
local function div() local z = 3.0 local t = {} t[1] = z / z return t[1] end
local function sub() local z = 3.0 local t = {} t[1] = z - z return t[1] end
local function add() local z = 3.0 local t = {} t[1] = z + z return t[1] end
local function field() local z = 3.0 local t = {} t.a = z / z return t.a end
local function constructor() local z = 3.0 local t = { z / z } return t[1] end
local function nan() local z = 0.0 local t = { z / z } return t[1] end

check(mul(), 9.0, 'z * z')
check(div(), 1.0, 'z / z')
check(sub(), 0.0, 'z - z')
check(add(), 6.0, 'z + z')
check(field(), 1.0, 'field z / z')
check(constructor(), 1.0, 'constructor z / z')
local n = nan()
assert(n ~= n, 'constructor 0.0 / 0.0: expected nan')

print '88 Ok'
