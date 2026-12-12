#!/usr/bin/env lua

local <const> D, U, R, L = 1, 2, 3, 4
local di = { 1, -1, 0,  0 }
local dj = { 0,  0, 1, -1 }
local rooms = {}
local cache = {}
local wall = ('#'):byte()
local n

local function solve(room, level, dstart, dend)
    if not cache[room] then cache[room] = {} end
    if not cache[room][level] then cache[room][level] = { {}, {}, {}, {} } end
    local result = cache[room][level][dstart][dend]
    if result then return result end
    result = -1

    local dist = {}
    for i = 1, n do
        dist[i] = {}
        for j = 1, n do
            dist[i][j] = {}
        end
    end
    local open = {}
    local nopen = 0

    local start = { i = (n + 1) // 2, j = (n + 1) // 2 }
    if dstart == D then start.i = 1
    elseif dstart == U then start.i = n
    elseif dstart == R then start.j = 1
    elseif dstart == L then start.j = n
    end
    table.insert(open, { i = start.i, j = start.j, d = dstart })
    dist[start.i][start.j][dstart] = 0

    while #open > 0 do
        local u = table.remove(open)
        local udist = dist[u.i][u.j][u.d]
        for d = 1, 4 do
            if d == ((u.d - 1) ~ 1) + 1 then goto continue end
            local v = { i = u.i + di[d], j = u.j + dj[d], d = d }
            local inbounds = v.i >= 1 and v.j >= 1 and v.i <= n and v.j <= n
            local atend = not inbounds and v.d == dend
            local vroom = inbounds and rooms[room][level > 0 and 1 or 2][v.i][v.j] or wall
            if vroom ~= wall or atend then
                local uvdist = 1
                if level > 0 then
                    local uroom = rooms[room][level > 0 and 1 or 2][u.i][u.j]
                    uvdist = solve(uroom, level - 1, u.d, v.d)
                end
                if uvdist > 0 then
                    if atend then
                        result = udist + uvdist
                        goto done
                    end
                    if not dist[v.i][v.j][v.d] then
                        dist[v.i][v.j][v.d] = udist + uvdist
                        table.insert(open, v)
                    end
                end
            end
            ::continue::
        end
    end

    ::done::
    --print(("r:%c l:%d s:%d e:%d d:%d"):format(room, level, dstart, dend, result))
    cache[room][level][dstart][dend] = result
    return result
end

local input = io.open("day12.txt")
local text = input:read("a")
local room

for para in text:gsub("\n\n", "\0"):gmatch("[^\0]+") do
    local name = para:match('Room "(.)":')
    if name then
        room = {}
        rooms[name:byte()] = room
    else
        local grid = {}
        for line in para:gmatch("[^\n]+") do
            local row = table.pack(line:byte(1, #line))
            n = n or #row
            assert(n == #row)
            table.insert(grid, row)
        end
        assert(n == #grid)
        table.insert(room, grid)
    end
end

local dist = solve(('T'):byte(), 8 + 1, R, R) - 1
print("dist", dist)
