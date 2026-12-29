-- BYTECODE_JIT_ISSUES.md Bug-4 (#339): in JIT code a numeric 'for' loop with integer
-- start and step but a float limit had a float loop variable, and strings were rejected.

-- The bounds are parameters, so that the loop uses OP_FORPREP
local function loop(a, b, s)
  local r = {}
  for i = a, b, s do
    r[#r + 1] = tostring(i)
    if #r == 4 then break end
  end
  return table.concat(r, " ")
end

local function check(expected, a, b, s)
  local actual = loop(a, b, s)
  if actual ~= expected then
    error(("%s, %s, %s\nexpected: %s\nactual: %s"):format(a, b, s, expected, actual), 2)
  end
end

local function check_error(expected, a, b, s)
  local ok, msg = pcall(loop, a, b, s)
  if ok or not msg:find(expected, 1, true) then
    error(("%s, %s, %s\nexpected error: %s\nactual: %s"):format(a, b, s, expected, tostring(msg)), 2)
  end
end

local maxi, mini = math.maxinteger, math.mininteger
local inf, nan = 1/0, 0/0

-- integer start and step: the limit is rounded and the loop variable is an integer
check("1 2 3", 1, 3, 1)
check("1 2 3", 1, 3.0, 1)
check("1", 1, 1.5, 1)
check("", 1, 0.5, 1)
check("1 3", 1, 4.5, 2)
check("3 2", 3, 1.5, -1)
check("-1 -2", -1, -2.5, -1)
check("-3 -2", -3, -1.5, 1)
check("", 1, 1.5, -1)

-- limits outside the range of integers
check("1 2 3 4", 1, inf, 1)
check("", 1, -inf, 1)
check("1 0 -1 -2", 1, -inf, -1)
check("", 1, inf, -1)
check("1 2 3 4", 1, 2^63, 1)
check("", 1, 2^63, -1)
check("", mini, -inf, 1)
check("", maxi, inf, -1)
check("", 1, nan, 1)
check("1 0 -1 -2", 1, nan, -1)

-- values that a float cannot represent
check("9007199254740993 9007199254740994 9007199254740995 9007199254740996",
  9007199254740993, 9007199254740996.0, 1)

-- a float start or step gives a float loop
check("1.0 2.0 3.0", 1.0, 3, 1)
check("1.0 2.0 3.0", 1, 3, 1.0)
check("1.0 1.5 2.0", 1, 2, 0.5)
check("3.0 2.0", 3.0, 1.5, -1)
check("", 1.0, nan, 1)

-- strings are converted; a string start or step gives a float loop
check("1 2 3", 1, "3", 1)
check("1 2", 1, "2.5", 1)
check("1 2 3", 1, "0x3", 1)
check("1.0 2.0", "1", 2, 1)
check("1.0 2.0", 1, 2, "1")
check("1.0 2.0", "1", "2", "1")

check_error("limit must be a number", 1, "x", 1)
check_error("limit must be a number", 1, nil, 1)
check_error("limit must be a number", 1.0, {}, 1)
check_error("limit must be a number", "x", "x", "x")
check_error("step must be a number", 1, 2, "x")
check_error("step must be a number", "x", 2, {})
check_error("initial value must be a number", "x", 2, 1)
check_error("initial value must be a number", {}, 2, 1)

-- the loop variable can be used as an index of a typed array
do
  local a: number[] = {1, 2, 3, 4}
  local b: integer[] = {1, 2, 3, 4}
  local n, sum = 4, 0
  for i = 1, n / 2 do sum = sum + a[i] + b[i] end
  assert(sum == 6)
  for i = n, n / 2, -1 do a[i] = 10; b[i] = 20 end
  assert(a[1] == 1 and a[2] == 10 and a[4] == 10 and b[1] == 1 and b[2] == 20)
end

-- nested loops, and an integer and a float loop that use the same registers
do
  local r = {}
  local n = 5
  for i = 1, n / 2 do
    for j = i, n / 2 do r[#r + 1] = i .. j end
  end
  for i = 1.0, n / 2 do r[#r + 1] = tostring(i) end
  for i = 1, n / 2 do r[#r + 1] = tostring(i) end
  assert(table.concat(r, " ") == "11 12 22 1.0 2.0 1 2")
end

print("OK")
