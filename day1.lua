#!/usr/bin/env lua

local file = io.open("day1.txt")
local ids = {}
local counts = {}

for x in file:lines("n") do
    local c = counts[x] or 0
    if c == 0 then ids[#ids + 1] = x end
    counts[x] = c + 1
end

table.sort(ids, function(x, y) return counts[x] < counts[y] end)

local prodMax, prodMin = 1, 1
for i = 1, 3 do
    prodMax = prodMax * ids[#ids + 1 - i]
    prodMin = prodMin * ids[i]
end
print(prodMax, prodMin)
