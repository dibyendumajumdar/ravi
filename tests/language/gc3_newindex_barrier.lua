-- GC-3 #316: an assignment through __newindex that replaced the field holding the
-- __newindex table applied the write barrier to the new value, not to that table

local oldmode = collectgarbage("incremental")
local oldpause = collectgarbage("setpause", 100)
local oldstepmul = collectgarbage("setstepmul", 100)
do  -- incremental, at many points of the cycle
  collectgarbage("incremental", 0, 0, 6)
  local live = {}
  for i = 1, 2000 do live[i] = {i} end
  local parent, child = {}, {}
  for i = 1, 50 do
    parent[i] = {}
    child[i] = setmetatable({}, parent[i])
  end
  for r = 1, 300 do
    for i = 1, 50 do
      rawset(parent[i], "__newindex", parent[i])
      child[i].__newindex = {id = r}
    end
    collectgarbage("step", 0)
    for i = 1, 50 do
      local v = rawget(parent[i], "__newindex")
      assert(type(v) == "table" and v.id == r)
      assert(rawget(child[i], "__newindex") == nil)
    end
  end
  collectgarbage("incremental", 0, 0, 13)
end
do  -- generational; also through a chain of two tables, and another field
  collectgarbage("generational")
  local parent = {other = 1}
  parent.__newindex = parent
  local child = setmetatable({}, parent)
  local grandchild = setmetatable({}, {__newindex = child})
  collectgarbage()
  child.other = {x = "other"}
  collectgarbage("step", 0)
  grandchild.__newindex = {x = "hello"}
  collectgarbage("step", 0)
  local junk = {}
  for i = 1, 200 do junk[i] = {i} end
  assert(parent.other.x == "other" and parent.__newindex.x == "hello")
  rawset(parent, "__newindex", parent)
  child.__newindex = 10  -- not collectable
  assert(parent.__newindex == 10 and next(child) == nil and next(grandchild) == nil)
end
collectgarbage("incremental")
collectgarbage("setpause", oldpause)
collectgarbage("setstepmul", oldstepmul)
collectgarbage(oldmode)
print("GC-3 regression OK")
