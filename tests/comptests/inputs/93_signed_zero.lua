-- 0.0 and -0.0 are different constants even though they compare equal.
-- See Bug-26 in readthedocs/COMPILER_ISSUES.md
-- Each case is in its own function because constants are shared within a function.

local function sign(x)
    assert(math.type(x) == 'float' and x == 0, 'expected a float zero, got ' .. tostring(x))
    return 1 / x > 0 and '+' or '-'
end

-- The compiler does not support var args, so the values are passed in a table
local function check(expected, what, values)
    local got = ''
    for _, x in ipairs(values) do got = got .. sign(x) end
    assert(got == expected, what .. ': expected ' .. expected .. ' got ' .. got)
end

local function locals() local x = 0.0 local y = -0.0 return x, y end
check('+-', 'locals', { locals() })

local function locals_reversed() local y = -0.0 local x = 0.0 return x, y end
check('+-', 'locals, -0.0 first', { locals_reversed() })

local function typed() local x: number = 0.0 local y: number = -0.0 return x, y end
check('+-', 'typed locals', { typed() })

local function values() return -0.0, 0.0, -0.0, 0.0 end
check('-+-+', 'return values', { values() })

local function pass(a, b) return a, b end
local function arguments() return pass(0.0, -0.0) end
check('+-', 'arguments', { arguments() })

local function elements() return { 0.0, -0.0 } end
check('+-', 'table elements', elements())

local function fields() local t = { a = 0.0 } t.b = -0.0 return t.a, t.b end
check('+-', 'table fields', { fields() })

local function array() local a: number[] = { 0.0, -0.0 } a[3] = 0.0 a[4] = -0.0 a[1] = -0.0 return a end
check('--+-', 'number[] elements', array())

local function reassign() local x = 0.0 local y = x x = -0.0 return y, x end
check('+-', 'assignment', { reassign() })

local function branch(c) if c then return 0.0 else return -0.0 end end
check('+-', 'branches', { branch(true), branch(false) })

local function operands(x: number) return x * 0.0, x * -0.0 end
check('+-', 'operands', { operands(1.0) })

local function upvalues() local x = 0.0 local y = -0.0 return function() return x, y end end
check('+-', 'upvalues', { upvalues()() })

-- constant expressions that give zero
local function folded() return 0.0 * -1.0, 0.0 * 1.0, -(0.0), -(-0.0) end
check('-+-+', 'constant expressions', { folded() })

local function underflow() return 1e-400, -1e-400 end
check('+-', 'underflow', { underflow() })

-- an integer zero is a separate constant
local function mixed() return 0, -0.0, 0.0 end
do
    local i, n, p = mixed()
    assert(math.type(i) == 'integer' and i == 0, 'integer zero')
    check('-+', 'zeros next to an integer zero', { n, p })
end

-- the two constants still compare equal, and are the same table key
do
    local function equal() return 0.0 == -0.0 end
    assert(equal(), 'equality')
    local t = {}
    t[0.0] = 1
    t[-0.0] = 2
    assert(t[0] == 2 and t[0.0] == 2 and t[-0.0] == 2, 'table key')
end

-- other constants that compare in a special way
do
    local function special() return 0/0, 1/0, -(1/0), 0/0 end
    local a, b, c, d = special()
    assert(a ~= a and b == math.huge and c == -math.huge and d ~= d, 'nan and inf')
end

print '93 Ok'
