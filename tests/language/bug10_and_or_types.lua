-- Bug-10: the type of an 'and' or 'or' expression must be checked whichever operand gives the value
local ia, na, t = @integer[] {7}, @number[] {7}, {7}
local err = {}

-- each case is {a, b, expected}
local function check(line, f, cases)
  for _, c in ipairs(cases) do
    for round = 1, 2 do
      local ok, got = pcall(f, c[1], c[2])
      if c[3] == err then
        assert(not ok, line .. ': error expected, got ' .. tostring(got))
      else
        assert(ok, line .. ': ' .. tostring(got))
        assert(got == c[3] and math.type(got) == math.type(c[3]), line .. ': ' .. tostring(got))
      end
    end
  end
end

-- casts
check(1, function(a, b) return @integer(a or b) end, {{5, 1, 5}, {2.0, 1, 2}, {nil, 3.0, 3}, {'s', 1, err}, {t, 1, err}, {nil, 's', err}})
check(2, function(a, b) return @integer(a and b) end, {{1, 5, 5}, {1, 5.0, 5}, {false, 5, err}, {nil, 5, err}})
check(3, function(a, b) return @number(a or b) end, {{5, 1, 5.0}, {2.5, 1, 2.5}, {nil, 3, 3.0}, {'s', 1, err}, {t, 1, err}})
check(4, function(a, b) return @integer(a or b) + 1 end, {{2.0, 1, 3}, {nil, 2.0, 3}, {'s', 1, err}})
check(5, function(a, b) return @string(a or b) end, {{'s', 1, 's'}, {nil, 's', 's'}, {5, 's', err}, {t, 's', err}})
check(6, function(a, b) return @table(a or b) end, {{t, 1, t}, {nil, t, t}, {5, t, err}, {'s', t, err}})
check(7, function(a, b) return @closure(a or b) end, {{check, 1, check}, {nil, check, check}, {5, check, err}})
check(8, function(a, b) return (@integer[](a or b))[1] end, {{ia, 1, 7}, {nil, ia, 7}, {5, ia, err}, {'abc', ia, err}, {na, ia, err}, {t, ia, err}, {check, ia, err}})
check(9, function(a, b) return (@number[](a or b))[1] end, {{na, 1, 7.0}, {nil, na, 7.0}, {5, na, err}, {'abc', na, err}, {ia, na, err}, {t, na, err}})
check(10, function(a, b) local p: table = {5} return (@integer[](p or {3}))[1] end, {{1, 1, err}})

-- the last operand is a constant
check(20, function(a) return @integer(a or 10) + 1 end, {{nil, 0, 11}, {2.0, 0, 3}, {'s', 0, err}})
check(21, function(a) return @number(a or 1.5) end, {{nil, 0, 1.5}, {2, 0, 2.0}, {'s', 0, err}})
check(22, function(a) return @string(a or 'x') end, {{nil, 0, 'x'}, {'s', 0, 's'}, {5, 0, err}})

-- assignments
check(30, function(a, b) local x: integer = 1 x = a or b return x + 1 end, {{5, 1, 6}, {2.0, 1, 3}, {nil, 3.0, 4}, {'s', 1, err}, {t, 1, err}, {check, 1, err}})
check(31, function(a, b) local x: integer = 1 x = a and b return x + 1 end, {{1, 5, 6}, {false, 5, err}, {nil, 5, err}, {1, 's', err}})
check(32, function(a, b) local x: number = 1.0 x = a or b return x + 1.0 end, {{5, 1, 6.0}, {2.5, 1, 3.5}, {nil, 3, 4.0}, {'s', 1, err}})
check(33, function(a, b) local x: integer = 1 x = a or tonumber(b) return x + 1 end, {{2.0, 1, 3}, {nil, 5, 6}, {'s', 1, err}, {nil, 'x', err}})
check(34, function(a, b) local x: string = 'q' x = a or b return x end, {{'s', 1, 's'}, {nil, 's', 's'}, {5, 's', err}})
check(35, function(a, b) local x: closure x = a or b return x end, {{check, 1, check}, {5, check, err}})
check(36, function(a, b) local x: table = {} x = a or b return x end, {{t, 1, t}, {nil, t, t}, {'s', t, err}, {5, t, err}})
check(37, function(a, b) local x: integer[] = {1} x = a or b return x[1] end, {{ia, 1, 7}, {nil, ia, 7}, {5, ia, err}, {t, ia, err}, {na, ia, err}})
check(38, function(a, b) local x: number[] = {1} x = a or b return x[1] end, {{na, 1, 7.0}, {5, na, err}, {ia, na, err}})
check(39, function(a, b) local x: integer, y: integer = 1, 2 x, y = a or b, b and a return x * 10 + y end, {{4.0, 5, 44}, {'s', 5, err}, {nil, 5, err}})
check(40, function(a, b) local x: integer = 1 x = x or b return x end, {{1, 's', 1}})
check(41, function(a, b) local x: integer, y: integer = 3, 4 x = y or x return x end, {{1, 1, 4}})

-- declarations with a table constructor
check(50, function(a) local x: integer[] = a or {3} return x[1] end, {{nil, 0, 3}, {ia, 0, 7}, {5, 0, err}, {'abc', 0, err}, {t, 0, err}, {na, 0, err}})
check(51, function(a) local x: number[] = a or {3} return x[1] end, {{nil, 0, 3.0}, {na, 0, 7.0}, {5, 0, err}, {t, 0, err}, {ia, 0, err}})
check(52, function(a) local x: integer[] = a and {3} return x[1] end, {{1, 0, 3}, {nil, 0, err}, {false, 0, err}})
check(53, function(a) local z: integer, x: integer[], y: number[] = 1, a or {3}, {4} return x[1] + z end, {{nil, 0, 4}, {ia, 0, 8}, {5, 0, err}})

-- the operands do not change
check(60, function(a, b) local x = @integer(a or b) return a end, {{2.0, 1, 2.0}})
check(61, function(a, b) local x: integer = 1 x = a or b return a end, {{2.0, 1, 2.0}})

print 'OK'
