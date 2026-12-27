-- Bug-9: a cast to number or integer, or an assignment to a typed variable, must not change the source variable
local id = function(...) return ... end

local function check(line, f, ...)
  local want = table.pack(...)
  for round = 1, 2 do
    local got = table.pack(f())
    assert(want.n == got.n, line)
    for i = 1, want.n do
      assert(want[i] == got[i] and math.type(want[i]) == math.type(got[i]), line .. ': ' .. tostring(got[i]))
    end
  end
end

-- typed variables
check(1, function() local x: integer = 5 local y = @number x return x + 1, y end, 6, 5.0)
check(2, function() local x: number = 5.0 local y = @integer x return x + 1.0, y end, 6.0, 5)
check(3, function() local x: integer = 5 local y = @number(x) return x, y end, 5, 5.0)
check(4, function() local x: integer = 5 return @number x + x, x + @number x, x * 2 + @number x * x - x, x end, 10.0, 10.0, 30.0, 5)
check(5, function() local x: integer = 5 local t = {@number x, x, [@number x + 4] = 1, k = @number x} return t[1], t[2], t[9], t.k end, 5.0, 5, 1, 5.0)
check(6, function() local x: integer = 5 return id(x, @number x, x) end, 5, 5.0, 5)
check(7, function() local x: integer = 5 local function q() return x end local y = @number x return q(), y end, 5, 5.0)
check(8, function() local x: integer = 5 local function q() local y = @number x return y, x end return q() end, 5.0, 5)
check(9, function() local function f(x: integer) return @number x, x + 1 end return f(5) end, 5.0, 6)
check(10, function() local s: integer = 0 for i = 1, 3 do local y = @number i s = s + i end return s end, 6)
check(11, function() local x: integer = 5 local z: number = 1.0 z = @number x return x, z end, 5, 5.0)
check(12, function() local x: integer = 5 local a: number[] = {} a[1] = @number x return x, a[1] end, 5, 5.0)
check(13, function() local x: integer = 5 for i = 1, 9 do if @number x > 3.0 and x < 6 then x = x - 1 end end return x end, 3)
check(14, function() local x: integer = 5 return -@number x, @number x .. '|' .. x end, -5.0, '5.0|5')
check(15, function() local x: integer = 3 local z = 0.0 for i = @number x, 5.0 do z = z + i end return z, x end, 12.0, 3)
check(16, function() local x: number = 2.0 local a: integer[] = {4, 5} a[@integer x] = a[@integer x] + 1 return a[@integer x], x + 1.0 end, 6, 3.0)
check(17, function() local x: integer = 5 x = @integer @number x return x end, 5)
check(18, function() local x: integer, y: integer = 5, 6 local a: number, b: number = @number x, @number y return a, b, x, y end, 5.0, 6.0, 5, 6)

-- variables without a type
check(20, function() local x = id(5) local y: number = @number x return x, y end, 5, 5.0)
check(21, function() local x = id(5.0) local y: integer = @integer x return x, y end, 5.0, 5)
check(22, function() local x = id(5) x = @number x return x end, 5.0)
check(23, function() local a, b = id(1), id(2) a, b = @number b, @number a return a, b end, 2.0, 1.0)
check(24, function() local function f(x) return @number x, x end return f(5) end, 5.0, 5)

-- assignment to a typed variable
check(30, function() local y = id(2.0) local x: integer = 1 x = y return x, y end, 2, 2.0)
check(31, function() local y = id(2) local x: number = 1.0 x = y return x, y end, 2.0, 2)
check(33, function() local y = id(2.0) local x: integer = y return x, y end, 2, 2.0)
check(34, function() local x: integer = 1 local function s(y) x = y return y end return s(2.0), x end, 2.0, 2)

-- the checks still work
for _, v in ipairs {'5', 'x', {}, true, 5.5} do
  assert(not pcall(function() return @integer v end))
  assert(not pcall(function() local x: integer = 1 x = v end))
  assert(v == 5.5 or not pcall(function() return @number v end))
  assert(v == 5.5 or not pcall(function() local x: number = 1.0 x = v end))
end

print 'OK'
