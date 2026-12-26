-- source https://github.com/LuaJIT/LuaJIT-test-cleanup/blob/master/test/lang/andor.lua

do --- allcases
  local basiccases = {
    {"nil", nil},
    {"false", false},
    {"true", true},
    {"10", 10},
  }

  local mem = {basiccases}    -- for memoization

  local function allcases (n: integer)
    if mem[n] then return mem[n] end
    local res = {}
    -- include all smaller cases
    for _, v in ipairs(allcases(n - 1)) do
      res[#res + 1] = v
    end
    for i = 1, n - 1 do
      for _, v1 in ipairs(allcases(i)) do
        for _, v2 in ipairs(allcases(n - i)) do
    res[#res + 1] = {
      "(" .. v1[1] .. " and " .. v2[1] .. ")",
      v1[2] and v2[2]
    }
    res[#res + 1] = {
      "(" .. v1[1] .. " or " .. v2[1] .. ")",
      v1[2] or v2[2]
    }
        end
      end
    end
    mem[n] = res   -- memoize
    return res
  end

  -- Compiling a chunk is slow, so each chunk evaluates many expressions. Each one is
  -- in its own function, so that it is compiled as a return statement.
  local BATCH = 64

  local cases = allcases(4)
  for first = 1, #cases, BATCH do
    local last = math.min(first + BATCH - 1, #cases)
    local code = {"local r = {}"}
    for i = first, last do
      code[#code + 1] = string.format("r[%d] = (function() return %s end)()", i - first + 1, cases[i][1])
    end
    code[#code + 1] = "return r"
    local res = compiler.load(table.concat(code, "\n"))()
    for i = first, last do
      local v = cases[i]
      local got = res[i - first + 1]
      if got ~= v[2] then
        error("bad condition eval " .. v[1] .. " expected " .. tostring(v[2]) .. " got " .. tostring(got))
      end
    end
  end
end


print '77 Ok'