#!/usr/bin/env lua

local file = io.open("day2.txt")
local index1 = {}
local index2 = {}
for i = 1, 6 do
    index1[string.byte("roygbv", i)] = i - 1
    index2[string.byte("rvbgyo", i)] = i - 1
end

local function dist(x, y)
    local d = (y + 6 - x % 6) % 6
    return d ~= 0 and d or 6
end

local function walk(prog)
    local d = 0
    for _, x in ipairs(prog) do
        d = d + dist(d, index1[x])
    end
    return d
end

for line in file:lines("l") do
    local prog = table.pack(line:byte(1, #line))
    local dist1 = walk(prog)
    table.sort(prog, function(x, y) return index2[x] < index2[y] end)
    local dist2 = walk(prog)
    print(dist1, dist2)
end
