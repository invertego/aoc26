#!/usr/bin/env lua

local input = io.open("day8.txt"):read("a")
local seed = input:match("Seed: (%w+)")
local pstart = tonumber(input:match("Password start: (%d+)"))
local plength = tonumber(input:match("Password length: (%d+)"))

local function f(i)
    local x = i - #seed - 1.0
    local y = math.floor(math.sqrt(0.25 + 2.0 * x) - 0.5)
    local z = y * (y + 1) / 2
    local n = math.tointeger(y)
    local o = math.tointeger(x - z)
    local j = 2 * n - o + 1
    if j <= #seed then
        return seed:sub(j, j)
    end
    return f(j)
end

local function solve(pstart)
    for i = pstart, pstart + plength - 1 do
        io.write(f(i))
    end
    print()
end

solve(pstart)
solve(pstart + 100000000000000.0)
