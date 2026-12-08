#!/usr/bin/env lua

local input = io.open("day7.txt")
local coords = {}
local rules = {}

local function lookup(name)
    local coord = coords[name] or { name = name }
    coords[name] = coord
    return coord
end

for line in input:lines() do
    local r = { coords = {} }
    rules[#rules + 1] = r

    local n1, x, y = line:match("(%w+) is at (%d+),(%d+)")
    if n1 then
        r.op = "Assign"
        r.coords[1] = lookup(n1)
        r.x = tonumber(x)
        r.y = tonumber(y)
    end

    local n1, sx, x, sy, y, n2 = line:match("(%w+) is (.)(%d+),(.)(%d+) from (%w+)")
    if n1 then
        r.op = "Relative"
        r.coords[1] = lookup(n1)
        r.coords[2] = lookup(n2)
        r.x = tonumber(x)
        r.y = tonumber(y)
        if sx == '-' then r.x = -r.x end
        if sy == '-' then r.y = -r.y end
    end

    local n1, n2, n3 = line:match("(%w+) is between (%w+) and (%w+)")
    if n1 then
        r.op = "Between"
        r.coords[1] = lookup(n1)
        r.coords[2] = lookup(n2)
        r.coords[3] = lookup(n3)
    end
end

local shovel = coords["SHOVEL"]
while not shovel.f do
    for _, r in ipairs(rules) do
        local c = r.coords
        if r.op == "Assign" then
            if not c[1].f then
                c[1].x = r.x
                c[1].y = r.y
                c[1].f = true
            end
        elseif r.op == "Relative" then
            if not c[1].f and c[2].f then
                c[1].x = c[2].x + r.x
                c[1].y = c[2].y + r.y
                c[1].f = true
            elseif c[1].f and not c[2].f then
                c[2].x = c[1].x - r.x
                c[2].y = c[1].y - r.y
                c[2].f = true
            end
        elseif r.op == "Between" then
            if not c[1].f and c[2].f and c[3].f then
                c[1].x = (c[2].x + c[3].x) // 2
                c[1].y = (c[2].y + c[3].y) // 2
                c[1].f = true
            elseif c[1].f and not c[2].f and c[3].f then
                c[2].x = c[1].x * 2 - c[3].x
                c[2].y = c[1].y * 2 - c[3].y
                c[2].f = true
            elseif c[1].f and c[2].f and not c[3].f then
                c[3].x = c[1].x * 2 - c[2].x
                c[3].y = c[1].y * 2 - c[2].y
                c[3].f = true
            end
        end
    end
end

print(shovel.x .. "," .. shovel.y)
