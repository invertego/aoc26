local input = io.open("day7.txt")
local vars = {}
local rows = {}

for line in input:lines() do
    local row = {}

    local n1, x, y = line:match("(%w+) is at (%d+),(%d+)")
        if n1 then
        vars[n1] = true
        row = { [n1] = 1, x = x, y = y }
    end

    local n1, sx, x, sy, y, n2 = line:match("(%w+) is (.)(%d+),(.)(%d+) from (%w+)")
    if n1 then
        vars[n1], vars[n2] = true, true
        row = { [n1] = 1, [n2] = -1, x = tonumber(sx .. x), y = tonumber(sy .. y) }
    end

    local n1, n2, n3 = line:match("(%w+) is between (%w+) and (%w+)")
    if n1 then
        vars[n1], vars[n2], vars[n3] = true, true, true
        row = { [n1] = 2, [n2] = -1, [n3] = -1, x = 0, y = 0 }
    end

    rows[#rows + 1] = row
end

for n, _ in pairs(vars) do
    local f
    for _, r in ipairs(rows) do
        if r[n] and r[n] ~= 0 then
            local nonzero = false
            for n2, _ in pairs(vars) do
                if n == n2 then break end
                if r[n2] and r[n2] ~= 0 then
                    nonzero = true
                    break
                end
            end
            if not nonzero then
                f = r
                break
            end
        end
    end
    if f then
        for _, r in ipairs(rows) do
            if r ~= f and r[n] and r[n] ~= 0 then
                local m = -r[n] / f[n]
                for k, v in pairs(f) do
                    r[k] = (r[k] or 0) + v * m
                end
            end
        end
    end
end

function solve(target)
    for _, r in ipairs(rows) do
        local nonzero = false
        for n, v in pairs(r) do
            if not (n == "x" or n == "y" or n == target or v == 0) then
                nonzero = true
                break
            end
        end
        if not nonzero then
            print(math.tointeger(r.x / r[target]) .. "," .. math.tointeger(r.y / r[target]))
            break
        end
    end
end

solve("SHOVEL")
solve("X")
