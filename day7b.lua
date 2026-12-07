#!/usr/bin/env lua

local input = io.open("day7.txt")
local z3input = "day7z3_in.txt"
local z3output = "day7z3_out.txt"
local z3 = io.open(z3input, "w")
local names = {}
local asserts = {}

for line in input:lines() do
    local n1, x, y = line:match("(%w+) is at (%d+),(%d+)")
    if n1 then
        names[n1] = true
        table.insert(asserts, ("(= %sx %s)"):format(n1, x))
        table.insert(asserts, ("(= %sy %s)"):format(n1, y))
    end

    local n1, sx, x, sy, y, n2 = line:match("(%w+) is (.)(%d+),(.)(%d+) from (%w+)")
    if n1 then
        names[n1] = true
        names[n2] = true
        table.insert(asserts, ("(= %sx (%s %sx %s))"):format(n1, sx, n2, x))
        table.insert(asserts, ("(= %sy (%s %sy %s))"):format(n1, sy, n2, y))
    end

    local n1, n2, n3 = line:match("(%w+) is between (%w+) and (%w+)")
    if n1 then
        names[n1] = true
        names[n2] = true
        names[n3] = true
        table.insert(asserts, ("(= %sx (/ (+ %sx %sx) 2))"):format(n1, n2, n3))
        table.insert(asserts, ("(= %sy (/ (+ %sy %sy) 2))"):format(n1, n2, n3))
    end
end

for n, _ in pairs(names) do
    z3:write("(declare-const " .. n .. "x Real)\n")
    z3:write("(declare-const " .. n .. "y Real)\n")
end

for _, a in ipairs(asserts) do
    z3:write("(assert " .. a .. ")\n")
end

z3:write("(minimize SHOVELx)\n")
z3:write("(minimize SHOVELy)\n")
z3:write("(minimize Xx)\n")
z3:write("(minimize Xy)\n")

z3:write("(check-sat)\n")
z3:write("(get-objectives)\n")

z3:close()

os.execute("z3 " .. z3input .. " > " .. z3output)

local z3 = io.open(z3output, "r")
local objectives = {}

for line in z3:lines() do
    local n, x = line:match("%((%w+) (%d+)%)")
    if n then objectives[n] = x end
end

print(objectives["SHOVELx"] .. "," .. objectives["SHOVELy"])
print(objectives["Xx"] .. "," .. objectives["Xy"])
