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

local function visit(value, depth, maxdepth, visited, allpaths)
    local sum = 0
    if not visited[value] then
        visited[value] = true
        sum = sum + value
    end
    if depth < maxdepth then
        for _, button in ipairs(buttons) do
            local newval = button(value)
            if newval <= 9999 and (allpaths or not visited[newval]) then
                sum = sum + visit(newval, depth + 1, maxdepth, visited, allpaths)
            end
        end
    end
    return sum
end

local sum = {}
sum[1] = visit(0, 0, 3, {}, true)
sum[2] = visit(0, 0, math.maxinteger, {}, false)

print(sum[1], sum[2])
