-- #329: integer arithmetic wraps around. The generated C must calculate as
-- unsigned, because signed overflow is undefined in C. The JIT gives the right
-- results either way, so the check that matters is the one of the generated C.
local max: integer, min: integer = 0x7fffffffffffffff, 0x8000000000000000

local function add(a: integer, b: integer) return a + b end
local function sub(a: integer, b: integer) return a - b end
local function mul(a: integer, b: integer) return a * b end
local function neg(a: integer) return -a end
local function shr(a: integer, b: integer) return a >> b end
local function increases(a: integer) return a + 1 > a end
local function decreases(a: integer) return a - 1 < a end
local function negate_to_positive(a: integer) if a < 0 then a = -a end return a >= 0 end
local function constants(a: integer) return a + 0x7fffffffffffffff, a - 0x8000000000000000, a * -3 end

assert(add(max, 1) == min)
assert(add(min, -1) == max)
assert(sub(min, 1) == max)
assert(sub(0, min) == min)
assert(mul(max, 2) == -2)
assert(mul(min, -1) == min)
assert(neg(min) == min)
assert(neg(5) == -5)
assert(shr(5, min) == 0)
assert(shr(5, -1) == 10)
assert(shr(-1, 1) == max)
assert(increases(5) and not increases(max))
assert(decreases(5) and not decreases(min))
assert(negate_to_positive(-5) and not negate_to_positive(min))
local x, y, z = constants(max)
assert(x == -2 and y == -1 and z == 0x8000000000000003)
print 'OK'
