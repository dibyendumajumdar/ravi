-- The variables of a for loop are only visible in the loop body; a name used in the
-- loop's expressions must refer to the outer variable.
-- See Bug-24 in readthedocs/COMPILER_ISSUES.md

local function check(got, expected, what)
    assert(got == expected, what .. ': expected ' .. tostring(expected) .. ' got ' .. tostring(got))
end

-- numeric loops
do
    local r = 0
    local i = 3
    for i = i, 5 do r = r + i end
    check(r, 12, 'initial value')
    check(i, 3, 'outer variable is unchanged')

    r = 0
    local n = 3
    for n = 1, n do r = r + n end
    check(r, 6, 'limit')

    r = 0
    local s = 2
    for s = 1, 7, s do r = r + s end
    check(r, 16, 'step')

    r = 0
    s = -2
    for s = 7, 1, s do r = r + s end
    check(r, 16, 'negative step')

    r = 0
    local t: integer = 3
    for t = t, t + 2 do r = r + t end
    check(r, 12, 'typed outer variable')

    r = 0
    for i = 1, 3 do for i = i, 3 do r = r + i end end
    check(r, 14, 'nested loops')

    r = 0
    for_scope_global = 2
    for for_scope_global = for_scope_global, 4 do r = r + for_scope_global end
    check(r, 9, 'global')
    check(for_scope_global, 2, 'global is unchanged')
    for_scope_global = nil

    r = 0
    local x = 3
    for x = (function() return x end)(), (function() x = 5 return x end)() do r = r + x end
    check(r, 12, 'closures in expressions')
    check(x, 5, 'outer variable set by closure')

    local a: integer[] = { 5, 6 }
    r = 0
    for a = 1, #a do r = r + a end
    check(r, 3, 'array length')
end

-- generic loops
do
    local r = 0
    local x = { 5, 6 }
    for _, x in ipairs(x) do r = r + x end
    check(r, 11, 'iterator argument')
    check(#x, 2, 'outer table is unchanged')

    r = 0
    for x, v in ipairs(x) do r = r + x * v end
    check(r, 17, 'first variable')

    r = 0
    local f = ipairs
    for f, x in f(x) do r = r + x end
    check(r, 11, 'iterator function')

    r = 0
    local a, b = ipairs { 4, 5 }
    for a, b in a, b, 0 do r = r + a * b end
    check(r, 14, 'explicit iterator values')

    r = 0
    local y = { { 1, 2 }, { 3, 4 } }
    for _, y in ipairs(y) do for _, y in ipairs(y) do r = r + y end end
    check(r, 10, 'nested loops, generic')

    local function param(p) local r = 0 for _, p in ipairs(p) do r = r + p end return r, #p end
    local r1, r2 = param { 5, 6, 7 }
    check(r1, 18, 'parameter')
    check(r2, 3, 'parameter is unchanged')

    local function upvalue()
        local fs = {}
        for _, x in ipairs(x) do fs[#fs + 1] = function() return x end end
        return fs[1]() * 10 + fs[2]()
    end
    check(upvalue(), 56, 'upvalue, and closures in the body')

    r = 0
    for _, _ENV in ipairs { { v = 1 }, { v = 2 } } do r = r + v end
    check(r, 3, '_ENV as loop variable')
end

print '90 Ok'
