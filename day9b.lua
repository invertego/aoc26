#!/usr/bin/env lua

local R, L, D, U = 1, 2, 4, 8
local di = { 0,  0, 1, -1, }
local dj = { 1, -1, 0,  0, }

local dot = '.'
local hash = '#'

local chartomask = {
    ['-'] = R | L,
    ['F'] = R | D,
    ['7'] = L | D,
    ['L'] = R | U,
    ['J'] = L | U,
    ['|'] = D | U,
}

local masktochar = {}
for k, v in pairs(chartomask) do
    masktochar[v] = k
end

local chartocost = {
    ['|'] = 2,
    ['-'] = 3,
    ['F'] = 5,
    ['7'] = 7,
    ['L'] = 11,
    ['J'] = 13,
    ['.'] = 0,
    ['#'] = 0,
}

local traces = {
    '-',
    'F',
    '7',
    'L',
    'J',
    '|',
}

local function flipdir(d)
    return ((d - 1) ~ 1) + 1
end

local function dirtomask(d)
    return 1 << (d - 1)
end

local function masktodir(m)
    for d = 1, 4 do
        if m & (1 << (d - 1)) ~= 0 then
            return d
        end
    end
    assert(false)
end

local function popcount(m)
    local n = 0
    while m > 0 do
        n = n + (m & 1)
        m = m >> 1
    end
    return n
end

local function connections(grid, i, j)
    local must, may = 0, 0
    for d = 1, 4 do
        local ni, nj = i + di[d], j + dj[d]
        local c = grid[ni] and grid[ni][nj] or hash
        local outgoing = dirtomask(d)
        local incoming = dirtomask(flipdir(d))
        if c == dot then
            may = may | outgoing
        elseif c == hash then
            -- nothing
        elseif (incoming & chartomask[c]) ~= 0 then
            may = may | outgoing
            must = must | outgoing
        end
    end
    return must, may
end

local function fix(grid)
    local count = 0
    for i = 1, #grid do
        for j = 1, #grid[i] do
            if grid[i][j] == dot then
                local must, may = connections(grid, i, j)
                if popcount(must) == 2 then
                    grid[i][j] = masktochar[must]
                    count = count + 1
                elseif popcount(may) == 2 then
                    grid[i][j] = masktochar[may]
                    count = count + 1
                end
            end
        end
    end
    return count
end

local plotstack = {}

local function plot(grid, i, j, c)
    table.insert(plotstack, { i, j, grid[i][j] })
    grid[i][j] = c
end

local function unplot(grid)
    local i, j, c = table.unpack(table.remove(plotstack))
    grid[i][j] = c
end

local function findcycle(grid, i, j)
    local indir = masktodir(chartomask[grid[i][j]])
    local travel = 0
    local visit = {}
    repeat
        local c = grid[i][j]
        if c == dot then return false end
        local m = chartomask[c]
        if not visit[i] then visit[i] = {} end
        visit[i][j] = true
        local outdir = masktodir(m & ~dirtomask(indir))
        i = i + di[outdir]
        j = j + dj[outdir]
        indir = flipdir(outdir)
        travel = travel + 1
    until visit[i] and visit[i][j]

    return travel < grid.traces
end

local function fixadjacent(grid, i, j)
    local open = {}
    for d = 1, 4 do
        table.insert(open, { i + di[d], j + dj[d] })
    end

    while #open > 0 do
        local i, j = table.unpack(table.remove(open))
        local c = grid[i] and grid[i][j] or hash
        if c == hash then goto continue end

        local must, may = connections(grid, i, j)
        if popcount(must) > 2 or popcount(may) < 2 then
            return false
        end
        
        if c == dot then
            local m = 0
            if popcount(must) == 2 then
                m = must
            elseif popcount(may) == 2 then
                m = may
            end

            if m ~= 0 then
                plot(grid, i, j, masktochar[m])
                if findcycle(grid, i, j) then
                    return false
                end

                for d = 1, 4 do
                    table.insert(open, { i + di[d], j + dj[d] })
                end
            end
        end
        ::continue::
    end

    return true
end

local function nextdot(grid, i, j)
    while i <= #grid do
        while j <= #grid[i] do
            if grid[i][j] == dot then
                return i, j
            end
            j = j + 1
        end
        i = i + 1
        j = 1
    end
    return nil
end

local function solve(grid, i, j)
    local i, j = nextdot(grid, i, j)
    if not i then return true end
    
    local must, may = connections(grid, i, j)
    for _, trace in ipairs(traces) do
        local m = chartomask[trace]
        -- must is a subset of m and m is a subset of may
        if (m & must) == must and (m & may) == m then
            local initplotstack = #plotstack
            plot(grid, i, j, trace)
            if not findcycle(grid, i, j) then
                if fixadjacent(grid, i, j) then
                    if solve(grid, i, j + 1) then
                        return true
                    end
                end
            end
            while #plotstack > initplotstack do
                unplot(grid)
            end
        end
    end

    return false
end

local function cost(grid)
    local sum = 0
    for i = 1, #grid do
        for j = 1, #grid[i] do
            local c = grid[i][j]
            local factor = i + (j - 1) * 1000
            sum = sum + chartocost[c] * factor
        end
    end
    return sum
end

local input = io.open("day9.txt")
local grid = { traces = 0 }
for line in input:lines() do
    local row = {}
    for tile in line:gmatch(".") do
        if tile ~= hash then
            grid.traces = grid.traces + 1
        end
        table.insert(row, tile)
    end
    table.insert(grid, row)
end

repeat until fix(grid) == 0
print(cost(grid))

solve(grid, 1, 1)
print(cost(grid))
