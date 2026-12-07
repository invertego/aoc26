#!/usr/bin/env lua

local verts = {}
local edges = {}
local grid = {}

local function insert(x,  y)
    edges[x] = edges[x] or {}
    if not edges[x][y] then
        edges[x][y] = true
        verts[x] = verts[x] or { n = 0 }
        verts[x].n = verts[x].n + 1
    end
end

local function erase(x, y)
    if edges[x][y] then
        edges[x][y] = nil
        verts[x].n = verts[x].n - 1
    end
end

local function connect(x, y)
    insert(x, y)
    insert(y, x)
end

local function disconnect(x, y)
    erase(x, y)
    erase(y, x)
end

local di = { 0, 1, 0, -1 }
local dj = { 1, 0, -1, 0 }

local ploti, plotj = 1, 1
local maxi, maxj = 0, 0

local function plot(x, d)
    --print(("plot %d: %d %d"):format(x, ploti, plotj))
    grid[ploti] = grid[ploti] or {}
    grid[ploti][plotj] = x
    verts[x].i = ploti
    verts[x].j = plotj
    if ploti > maxi then maxi = ploti end
    if plotj > maxj then maxj = plotj end
    ploti = ploti + di[d]
    plotj = plotj + dj[d]
end

local function plotinner(x, d)
    d = (d % 4) + 1
    local i = ploti + di[d]
    local j = plotj + dj[d]
    --print(("plotinner %d: %d %d"):format(x, i, j))
    grid[i] = grid[i] or {}
    grid[i][j] = x
    verts[x].i = i
    verts[x].j = j
end

local input = io.open("day6.txt")
for line in input:lines() do
    local x, ys = line:match("(%d+)-([%d,]+)")
    for y in ys:gmatch("%d+") do
        connect(tonumber(x), tonumber(y))
    end
end

local cur = nil
for x, v in pairs(verts) do
    if v.n == 2 then
        cur = x
        break
    end
end

local nxt = next(edges[cur])
while verts[cur].n ~= 0 do
    local pending = {}
    for d = 1, 4 do
        repeat
            plot(cur, d)
            disconnect(cur, nxt)
            cur = nxt
            nxt = nil
            for adj, _ in pairs(edges[cur]) do
                if verts[adj].n == 4 then
                    plotinner(adj, d)
                    table.insert(pending, { cur, adj })
                elseif verts[adj].n ~= 0 then
                    nxt = adj
                end
            end
            assert(nxt or verts[cur].n < 2)
        until verts[cur].n ~= 2
    end
    while #pending > 0 do
        local x, y = table.unpack(table.remove(pending))
        disconnect(x, y)
    end

    ploti = ploti + 1
    plotj = plotj + 1
    cur = grid[ploti][plotj]
    assert(cur)

    nxt = nil
    for adj, _ in pairs(edges[cur]) do
        if verts[adj].j == plotj + 1 then
            nxt = adj
            break
        end
    end
    assert(nxt or verts[cur].n == 0)
end

--[[for i = 1, maxi do
    for j = 1, maxj do
        io.write(("%5d"):format(grid[i][j]))
    end
    print()
end]]

print(grid[(1 + maxi) / 2][(1 + maxj) / 2])

if maxi > 3 then
    local deltai = verts[2].i - verts[1].i
    local deltaj = verts[2].j - verts[1].j
    local i = verts[2026].i - verts[1].i
    local j = verts[2026].j - verts[1].j
    if math.abs(deltai) ~= 18 then
        deltai, deltaj = deltaj, deltai
        i, j = j, i
    end
    if deltai > 0 then i = -i end
    if deltaj < 0 then j = -j end
    i = i + 47
    j = j + 30

    print(("%d,%d"):format(i, j))
end
