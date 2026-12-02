#!/usr/bin/env lua

local file = io.open("day2.txt")
local lookup1 = "roygbv"
local lookup2 = "rvbgyo"

local function index(l, c)
    return l:find(string.char(c)) - 1
end

local function dist(x, y)
    local d = (y + 6 - x % 6) % 6
    return d ~= 0 and d or 6
end

local function walk(line)
    local d = 0
    for i = 1, #line do
        local x = index(lookup1, line:byte(i))
        d = d + dist(d, x)
    end
    return d
end

for line in file:lines("l") do
    local dist1 = walk(line)

    local t = table.pack(line:byte(1, #line))
    table.sort(t, function(x, y)
        return index(lookup2, x) < index(lookup2, y)
    end)
    local line2 = string.char(table.unpack(t))
    local dist2 = walk(line2)

    print(dist1, dist2)
end
