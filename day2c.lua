#!/usr/bin/env lua

local file = io.open("day2.txt")

local function index(c)
    return string.find("roygbv", c) - 1
end

local function dist(x, y)
    local d = (y + 6 - x % 6) % 6
    return d ~= 0 and d or 6
end

for line in file:lines("l") do
	local counts = {}
	local dist1 = 0
    for i = 1, #line do
        local x = index(string.sub(line, i, i))
        dist1 = dist1 + dist(dist1, x)
        counts[x] = (counts[x] or 0) + 1
    end

    local dist2 = 0    
    for i = 1, 6 do
        local x = index(string.sub("rvbgyo", i, i))
        if (counts[x] or 0) ~= 0 then
            dist2 = dist2 + dist(dist2, x) + 6 * (counts[x] - 1)
        end
    end

    print(dist1, dist2)
end
