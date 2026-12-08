#!/usr/bin/env lua

local input = io.open("day8.txt"):read("a")
local seed = input:match("Seed: (%w+)")
local pstart = tonumber(input:match("Password start: (%d+)"))
local plength = tonumber(input:match("Password length: (%d+)"))

local buf = { seed:byte(1, #seed) }
local n = 1
while #buf < pstart + plength - 1 do
    for i = n * 2 - 1, n, -1 do
        buf[#buf + 1] = buf[i]
    end
    n = n + 1
end

for i = pstart, pstart + plength - 1 do
    io.write(string.char(buf[i]))
end
print()
