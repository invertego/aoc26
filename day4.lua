#!/usr/bin/env lua

local function solve(buf)
    local sum = 0
    local len = #buf
    local q = ('?'):byte()
    for n = 1, len do
        local fail = false
        for i = 1, n do
            local c = q
            local j = i
            while j <= len do
                if buf:byte(j) == q then
                    -- no-op
                elseif c == q then
                    c = buf:byte(j)
                elseif c ~= buf:byte(j) then
                    fail = true
                    goto done
                end
                j = j + n
            end
        end
    ::done::
        if not fail then
            sum = sum + n
            break
        end
    end
    return sum
end

local file = io.open("day4.txt")
local text = ""
local sum = { 0 , 0 }
for line in file:lines() do
    sum[1] = sum[1] + solve(line)
    text = text .. line
end
sum[2] = solve(text)
print(sum[1], sum[2])
