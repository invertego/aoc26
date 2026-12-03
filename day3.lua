#!/usr/bin/env lua

local a = {}
local function A(i, j) return a[i] and a[i][j] end
local tree = ("#"):byte()

local file = io.open("day3.txt")
for line in file:lines() do
    a[#a + 1] = table.pack(line:byte(1, #line))
end

local count1, count2 = 0, 0
for i0 = 1, #a - 1 do
    for j0 = 1, #a - 1 do
        if A(i0, j0) == tree then
            for i1 = i0, #a do
                for j1 = j0 + 1, #a do
                    if A(i1, j1) == tree then
                        local di, dj = i1 - i0, j1 - j0
                        local i2, j2 = i0 + dj, j0 - di
                        local i3, j3 = i2 + di, j2 + dj
                        if A(i2, j2) == tree and A(i3, j3) == tree then
                                --print(("(%d %d) (%d %d) (%d %d) (%d %d)"):format(
                                    --i0, j0, i1, j1, i2, j3, i3, j3))
                                if i0 == i1 then count1 = count1 + 1 end
                                count2 = count2 + 1
                        end
                    end
                end
            end
        end
    end
end

print(count1, count2)
