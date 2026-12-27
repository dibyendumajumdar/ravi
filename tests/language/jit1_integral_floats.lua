-- JIT Bug-1 #325: integral floats are converted when stored in an integer
-- local or integer[] element, in interpreted and JIT compiled code
local function id(...) return ... end
local huge = math.huge

-- each function stores v and returns the stored value
local forms = {
  -- OP_RAVI_MOVEI
  assign_call = function(v) local x: integer = 1; x = id(v); return x end,
  assign_multi_call = function(v) local x: integer, y: integer = 1, 2; x, y = id(v, v); assert(x == y); return x end,
  assign_swap = function(v) local x: integer, y: integer = 1, 2; local p, q = v, 5; x, y = p, q; assert(y == 5); return x end,
  assign_loop = function(v) local x: integer = 1; for i = 1, 3 do x = id(v) end return x end,
  -- OP_RAVI_IARRAY_SET
  array_call = function(v) local a: integer[] = {1}; a[1] = id(v); return a[1] end,
  array_local = function(v) local a: integer[] = {1, 1}; a[2] = v; return a[2] end,
  array_table = function(v) local t = {v}; local a: integer[] = {1}; a[1] = t[1]; return a[1] end,
  array_append = function(v) local a: integer[] = {1}; a[2] = v; assert(#a == 2); return a[2] end,
  array_index = function(v) local a: integer[] = {1, 1, 1}; for i = 1, 3 do a[i] = v end return a[3] end,
  -- forms that were already right
  assign_index = function(v) local t = {v}; local x: integer = 1; x = t[1]; return x end,
  assign_local = function(v) local x: integer = 1; x = v; return x end,
  declare = function(v) local x: integer = id(v); return x end,
  parameter = function(v) local function f(x: integer) return x end return f(v) end,
  upvalue = function(v) local x: integer = 1; local function f() x = v end f() return x end,
}
-- a number local stored in an array
local function array_number(v: number) local a: integer[] = {1}; a[1] = v; return a[1] end

local good = {
  {2, 2}, {2.0, 2}, {-3.0, -3}, {0.0, 0}, {-0.0, 0}, {2^53, 9007199254740992},
  {-2^63, math.mininteger}, {math.maxinteger, math.maxinteger}, {math.mininteger, math.mininteger},
  {4294967296.0, 4294967296},
}
local bad = {2.5, -0.5, 2^63, -2^64, huge, -huge, 0/0, 1e300, '2', '2.0', 'x', true, {}, print}

for round = 1, 2 do
  for name, f in pairs(forms) do
    for _, c in ipairs(good) do
      local r = f(c[1])
      assert(r == c[2] and math.type(r) == 'integer', name .. ' ' .. tostring(c[1]) .. ' ' .. tostring(r))
    end
    for i = 1, #bad do
      assert(not pcall(f, bad[i]), name .. ' accepted ' .. tostring(bad[i]))
    end
    assert(not pcall(f, nil), name .. ' accepted nil')
  end
  for _, c in ipairs(good) do
    if c[1] ~= math.maxinteger then  -- not exact as a float
      local r = array_number(c[1])
      assert(r == c[2] and math.type(r) == 'integer')
    end
  end
  for _, v in ipairs {2.5, 2^63, huge, -huge, 0/0} do assert(not pcall(array_number, v)) end
end

-- a value that is rejected leaves the variable and the array unchanged
do
  local x: integer = 7
  local a: integer[] = {7}
  assert(not pcall(function() local y: integer = 7; y = id(2.5) end))
  assert(not pcall(function() a[1] = id(2.5) end))
  assert(not pcall(function() a[2] = id(2.5) end))
  assert(x == 7 and a[1] == 7 and #a == 1)
end
print('ok')
