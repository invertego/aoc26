#!/usr/bin/env lua

local di = { 0, 1,  0, -1 }
local dj = { 1, 0, -1,  0 }

local wall = ("#"):byte()
local robot = ("@"):byte()
local shelter = ("S"):byte()

local function dfs(grid, dmap, start)
    local open = { start }
    dmap[start.i][start.j] = 0

    while #open > 0 do
        local u = table.remove(open)
        local dist = dmap[u.i][u.j]
        for d = 1, 4 do
            local v = { i = u.i + di[d], j = u.j + dj[d] }
            if not dmap[v.i][v.j] and grid[v.i][v.j] ~= wall then
                table.insert(open, v)
                dmap[v.i][v.j] = dist + 1
            end
        end
    end
end

local function qcreate()
    return { n = 0, min = 1 }
end

local function qsize(q)
    return q.n
end

local function qinsert(q, value, pri)
    assert(pri >= 1)
    for i = #q + 1, pri do q[i] = {} end
    local bucket = q[pri]
    table.insert(bucket, value)
    q.n = q.n + 1
    if pri < q.min then
        q.min = pri
    end
end

local function qremovemin(q)
    for pri = q.min, #q do
        local bucket = q[pri]
        if #bucket > 0 then
            local value = table.remove(bucket)
            q.n = q.n - 1
            q.min = pri
            return value
        end
    end
    assert(false)
end

local function key(state, starts, ends)
    local k = 0
    for i = 1, #state do
        local u, s, e = state[i], starts[i], ends[i]
        k = k * (e.i - s.i + 1) + (u.i - s.i)
        k = k * (e.j - s.j + 1) + (u.j - s.j)
    end
    return k
end

local function heuristic(state, dmap)
    local max = 0
    for i = 1, #state do
        local u = state[i]
        local dist = dmap[u.i][u.j]
        assert(dist)
        if dist > max then max = dist end
    end
    return max
end

local function bfs(grid, dmap, starts, ends)
    local function k(state) return key(state, starts, ends) end
    local function h(state) return heuristic(state, dmap) end
    local n = #starts
    local open = qcreate()
    local dist = {}

    starts.key = k(starts)
    ends.key = k(ends)
    qinsert(open, starts, h(starts))
    dist[starts.key] = 0

    while qsize(open) > 0 do
        local u = qremovemin(open)
        local udist = dist[u.key]
        for d = 1, 4 do
            local v = {}
            for i = 1, n do
                local uc = u[i]
                local vi, vj = uc.i + di[d], uc.j + dj[d]
                local g = grid[vi][vj]
                v[i] = g == wall and uc or { i = vi, j = vj }
            end
            v.key = k(v)
            local vdist = dist[v.key] or math.huge
            if udist + 1 < vdist then
                vdist = udist + 1
                if v.key == ends.key then return vdist end
                qinsert(open, v, vdist + h(v))
                dist[v.key] = vdist
            end
        end
    end
    assert(false)
end

local function solve(grid, prods)
    local starts = {}
    local ends = {}

    for j = 1, #grid[1] do
        for i = 1, #grid do
            if grid[i][j] == robot then
                table.insert(starts, { i = i, j = j })
            end
            if grid[i][j] == shelter then
                table.insert(ends, { i = i, j = j })
            end
        end
    end

    local sum = 0
    local dmap = {}
    for i = 1, #grid do dmap[i] = {} end
    for i = 1, #starts do
        dfs(grid, dmap, ends[i])
        sum = sum + dmap[starts[i].i][starts[i].j]
    end

    prods[1] = prods[1] * sum
    prods[2] = prods[2] * bfs(grid, dmap, starts, ends)
end

local input = io.open("day10.txt")
local text = input:read("a")
local prods = { 1, 1 }

for para in text:gsub("\n\n", "\0"):gmatch("[^\0]+") do
    local grid = {}
    for line in para:gmatch("[^\n]+") do
        local row = table.pack(line:byte(1, #line))
        table.insert(grid, row)
    end
    solve(grid, prods)
end

print(prods[1], prods[2])
