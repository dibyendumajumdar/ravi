-- Uses the IR instructions that do not appear in tests 00 to 52, so that the C
-- generated for every instruction is checked by test_codegen.lua.
-- The comment before each function names the instructions it is there for.
-- See readthedocs/COMPILER_CODEGEN_TESTS.md

-- BXOR
local function bxor(a, b) return a ~ b end
assert(bxor(5, 3) == 6)

-- BXORii
local function bxor_ii(a: integer, b: integer) return a ~ b end
assert(bxor_ii(5, 3) == 6)

-- MOD
local function mod(a, b) return a % b end
assert(mod(-7, 3) == 2)
assert(mod(5.5, 2) == 1.5)

-- POW
local function pow(a, b) return a ^ b end
assert(pow(2, 10) == 1024.0)

-- UNM
local function unm(a) return -a end
assert(unm(3) == -3)
assert(unm(2.5) == -2.5)

-- UNMi
local function unm_i(a: integer) return -a end
assert(unm_i(3) == -3)

-- UNMf
local function unm_f(a: number) return -a end
assert(unm_f(2.5) == -2.5)

-- SUBff
local function sub_ff(a: number, b: number) return a - b end
assert(sub_ff(5.5, 2.0) == 3.5)

-- DIVff
local function div_ff(a: number, b: number) return a / b end
assert(div_ff(5.0, 2.0) == 2.5)

-- DIVii
local function div_ii(a: integer, b: integer) return a / b end
assert(div_ii(5, 2) == 2.5)

-- EQff, LTff, LEff
local function compare_ff(a: number, b: number) return a == b, a < b, a <= b end
do
    local eq, lt, le = compare_ff(1.5, 2.5)
    assert(eq == false and lt == true and le == true)
    eq, lt, le = compare_ff(2.5, 2.5)
    assert(eq == true and lt == false and le == true)
end

-- MOVif
local function mov_if(a: integer) local f: number = a; return f end
assert(math.type(mov_if(3)) == 'float' and mov_if(3) == 3.0)

-- MOVfi
local function mov_fi(a: number) local i: integer = a; return i end
assert(math.type(mov_fi(3.0)) == 'integer' and mov_fi(3.0) == 3)
assert(not pcall(mov_fi, 3.5))

-- GET
local function get(t, k) return t[k] end
assert(get({x = 10}, 'x') == 10)

-- TGET
local function tget(t: table, k) return t[k] end
assert(tget({x = 20}, 'x') == 20)

-- TGETsk
local function tget_sk(t: table) return t.x end
assert(tget_sk({x = 30}) == 30)

-- TPUT
local function tput(t: table, k, v) t[k] = v end
do
    local t = {}
    tput(t, 'x', 40)
    assert(t.x == 40)
end

-- NEWIARRAY, IAPUT
local function iaput(v)
    local a: integer[] = {}
    a[1] = v
    return a
end
assert(iaput(7)[1] == 7)
assert(not pcall(iaput, 'x'))

-- FAPUT
local function faput(v)
    local a: number[] = {}
    a[1] = v
    return a
end
assert(faput(7.5)[1] == 7.5)
assert(not pcall(faput, 'x'))

-- TOCLOSURE
local function to_closure(f: closure) return f() end
assert(to_closure(function() return 8 end) == 8)
assert(not pcall(to_closure, 8))

-- TOSTRING
local function to_string(s: string) return s end
assert(to_string('abc') == 'abc')
assert(not pcall(to_string, {}))

-- TOTYPE
debug.getregistry().CodegenOpsType = { __name = 'CodegenOpsType' }
local function to_type(v: CodegenOpsType) return v end
do
    local v = setmetatable({}, debug.getregistry().CodegenOpsType)
    assert(to_type(v) == v)
    assert(not pcall(to_type, 'abc'))
end

-- C__NEW, C__UNSAFE
C__decl [[
typedef struct {
    int a, b;
} CodegenOpsStruct;
]]
local function embedded_C(i: integer)
    local j: integer
    local u = C__new('CodegenOpsStruct', 1)
    C__unsafe(i, j, u) [[
        CodegenOpsStruct *s = (CodegenOpsStruct *) u.ptr;
        s->b = i + 1;
        j = s->b;
    ]]
    return j
end
assert(embedded_C(41) == 42)

print 'codegen_ops Ok'
