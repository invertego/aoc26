#!/usr/bin/env lua

local patterns = {
    ["(%d)"] = function(a)
        return function(x) return x * 10 + a end
    end;
    ["%*(%d)"] = function(a)
        return function(x) return x * a end
    end;
    ["/(%d)"] = function(a)
        return function(x) return x // a end
    end;
    ["(%d)%->(%d)"] = function(a, b)
        return function(x) return tonumber((string.gsub(x, a, b))) end
    end;
    ["oct"] = function()
        return function(x) return tonumber(string.format("%o", x)) end
    end;
    ["bksp"] = function()
        return function(x) return x // 10 end
    end;
}

local file = io.open("day5.txt")
local buttons = {}
for label in file:read("a"):gmatch("%b[]") do
    for pattern, fn in pairs(patterns) do
        local a, b = label:match("%[" .. pattern .. "%]")
        if a then table.insert(buttons, fn(tonumber(a), tonumber(b))) end
    end
end

local sum = { 0 , 0 }
local visited = {}
local queue = { { 0, 0 } }
while #queue > 0 do
    local value, depth = table.unpack(table.remove(queue, 1))
    if depth <= 3 then sum[1] = sum[1] + value end
    sum[2] = sum[2] + value
    for _, button in ipairs(buttons) do
        local newval = button(value)
        if newval <= 9999 and not visited[newval] then
            visited[newval] = true
            table.insert(queue, { newval, depth + 1 })
        end
    end
end

print(sum[1], sum[2])
