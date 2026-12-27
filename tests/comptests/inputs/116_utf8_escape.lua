-- #289: the \u{XXX} escape was not supported
local compiler = require 'compiler'

local function check(literal, want)
  local f = assert(compiler.load('return ' .. literal))
  assert(f() == want, literal)
  assert(load('return ' .. literal)() == want, literal)
end

check([["\u{48}"]], 'H')
check([['a\u{48}b']], 'aHb')
check([["\u{0}|"]], '\0|')
check([["\u{7F}\u{80}"]], '\x7F\xC2\x80')
check([["\u{7FF}\u{800}"]], '\xDF\xBF\xE0\xA0\x80')
check([["\u{20AC}"]], '\xE2\x82\xAC')
check([["\u{FFFF}\u{10000}"]], '\xEF\xBF\xBF\xF0\x90\x80\x80')
check([["\u{1F600}"]], '\xF0\x9F\x98\x80')
check([["\u{10FFFF}"]], '\xF4\x8F\xBF\xBF')
check([["\u{7FFFFFFF}"]], '\xFD\xBF\xBF\xBF\xBF\xBF')
check([["\u{00000000048}1"]], 'H1')
check([["\u{e9}\u{E9}"]], '\xC3\xA9\xC3\xA9')
check([[#"\u{1F600}"]], 4)
check([[({["\u{41}"] = 5}).A]], 5)
check([["\\u{48}"]], '\\u{48}')
check('"' .. ([[\u{20AC}]]):rep(500) .. '"', ('\xE2\x82\xAC'):rep(500))

for _, s in ipairs {[["\u"]], [["\u48"]], [["\u{}"]], [["\u{G}"]], [["\u{48"]], [["\u{48G}"]], [["\u{ 48}"]], [["\u{80000000}"]], [["\u{]], [["\u]], [["\U{48}"]]} do
  assert(not pcall(function() return assert(compiler.load('return ' .. s)) end), s)
  assert(not load('return ' .. s), s)
end

print 'OK'
