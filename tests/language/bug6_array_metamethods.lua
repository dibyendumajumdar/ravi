-- Bug-6 #323: arrays reached through a metatable or the C API
local function same(what, ok1, v1, ok2, v2)
  if not ok1 then v1 = tostring(v1):gsub('^.-:%d+: ', ''):gsub(" %(.-%)$", '') end
  if not ok2 then v2 = tostring(v2):gsub('^.-:%d+: ', ''):gsub(" %(.-%)$", '') end
  if ok1 ~= ok2 or (v1 ~= v2 and (v1 == v1 or v2 == v2)) or math.type(v1) ~= math.type(v2) then
    error(string.format('%s: direct %s %s, through metatable %s %s', what, tostring(ok1), tostring(v1), tostring(ok2), tostring(v2)), 2)
  end
end
local function get(t, k) return t[k] end
local function set(t, k, v) t[k] = v end
local function contents(a) local r = {} for i = 1, #a do r[i] = math.type(a[i]) .. ':' .. a[i] end return table.concat(r, ',') end

local makers = {
  int = function() local a: integer[] = {10, 20, 30} return a end,
  num = function() local a: number[] = {1.5, 2.5, 3.5} return a end,
  fixed_int = function() return table.intarray(3, 1) end,
  fixed_num = function() return table.numarray(3, 1.5) end,
  slice = function() return table.slice(table.intarray(6, 4), 2, 3) end,
  slice_num = function() return table.slice(table.numarray(6, 4.5), 2, 3) end,
  large = function() return table.intarray(1000, 7) end,
}
local keys = {1, 2, 3, 4, 0, -1, 5, 1000, 1001, math.maxinteger, math.mininteger, 4294967297, 1.0, 1.5, true, print}
local values = {7, 7.0, 7.5, '8', '8.5', 'x', true, {}, 1e300, 0/0}
local count = 0
local function proxies(a, name, depth)
  local t = a
  for i = 1, depth do t = setmetatable({}, {[name] = t}) end
  return t
end
for name, make in pairs(makers) do
  for depth = 1, 3 do
    for _, own in ipairs {false, true} do
      local function new(ev, d)
        local a = make()
        if own then  -- the array's own metatable must be ignored
          setmetatable(a, {__index = function() error('array __index called') end,
                           __newindex = function() error('array __newindex called') end})
        end
        return a, proxies(a, ev, d)
      end
      for _, k in ipairs(keys) do
        local a, t = new('__index', depth)
        local ok1, v1 = pcall(get, a, k)
        same(name .. ' get ' .. tostring(k), ok1, v1, pcall(get, t, k))
        for _, v in ipairs(values) do
          local a1 = new('__newindex', depth)
          local a2, t2 = new('__newindex', depth)
          local ok1, e1 = pcall(set, a1, k, v)
          same(name .. ' set ' .. tostring(k) .. ' ' .. tostring(v), ok1, e1, pcall(set, t2, k, v))
          assert(contents(a1) == contents(a2))
          assert(next(t2) == nil)
          count = count + 1
        end
      end
      -- string keys, short and long, constant and not
      local long = string.rep('n', 60)
      for _, k in ipairs {'foo', long} do
        local a, t = new('__index', depth)
        local a2, t2 = new('__newindex', depth)
        for _, f in ipairs {function() return t[k] end, function() t2[k] = 1 end, function() return t.foo end,
                            function() t2.foo = 1 end, function() return t:foo() end,
                            function() return t:a_method_name_that_is_longer_than_forty_characters() end,
                            function() return a:a_method_name_that_is_longer_than_forty_characters() end} do
          local ok, e = pcall(f)
          assert(not ok and (e:find('incorrectly index a table value', 1, true) or e:find('index a string value', 1, true)), e)
        end
      end
    end
  end
  -- lua_getfield
  local ok, e = pcall(os.time, make())
  assert(not ok and e:find('incorrectly index a table value', 1, true), e)
end
-- an array as __index of the string metatable
local mt = getmetatable('')
local saved = mt.__index
local s: integer[] = {5, 6}
mt.__index = s
local r1, r2 = ('x')[2], pcall(function() return ('x').foo end)
mt.__index = saved
assert(r1 == 6 and not r2)
-- appending through __newindex
local a: number[] = {}
local t = setmetatable({}, {__newindex = a, __index = a})
for i = 1, 5000 do t[i] = i end
assert(#a == 5000 and t[5000] == 5000.0 and math.type(t[1]) == 'float')
collectgarbage()
assert(a[4999] == 4999.0)
-- ordinary chains still work
local x = setmetatable({}, {__index = {y = 1}, __newindex = function(t, k, v) rawset(t, k, v * 2) end})
x.z = 4
assert(x.y == 1 and x.z == 8 and x.q == nil)
if T then  -- lua_getfield, lua_setfield and lua_gettable on an array
  local a = table.intarray(3, 1)
  for _, p in ipairs {'getfield 2 foo; return 1', 'pushnum 1; setfield 2 foo; return 0'} do
    local ok, e = pcall(T.testC, p, a)
    assert(not ok and e:find('incorrectly index a table value', 1, true), e)
  end
  assert(T.testC('pushint 2; gettable 2; return 1', a) == 1)
end
print('ok', count)
