local function apply(range, arith, x)
    local lo, hi = range.lo, range.hi
    if arith == '+' then
        lo = lo + x
        hi = hi + x
    else
        lo = x - lo
        hi = x - hi
        lo, hi = hi, lo
    end
    return { lo = lo, hi = hi, count = range.count }
end

local function eval(range, comp, y)
    local lo, hi = range.lo, range.hi
    if comp then
        if comp == '<' then
            if not (hi < y) then hi = y - 1 end
        else
            if not (lo > y) then lo = y + 1 end
        end
    end
    return lo <= hi and { lo = lo, hi = hi, count = range.count }
end

local function solve1(instrs)
    local acc = 2026
    for _, instr in ipairs(instrs) do
        if instr.comp then
            if instr.comp == '<' then
                if not (acc < instr.y) then goto continue end
            else
                if not (acc > instr.y) then goto continue end
            end
        end
        if instr.arith == '+' then
            acc = acc + instr.x
        else
            acc = instr.x - acc
        end
        ::continue::
    end
    return acc
end

local function solve2(instrs)
    local ranges = { { lo = -1 << 48, hi = 1 << 48, 1, count = 1 } }
    for _, instr in ipairs(instrs) do
        local nextranges = {}
        for _, range in ipairs(ranges) do
            local nextrange = eval(range, instr.comp, instr.y)
            if nextrange then
                nextranges[#nextranges + 1] = apply(nextrange, instr.arith, instr.x)
            end
            if instr.comp then
                local comp, y
                if instr.comp == '<' then
                    comp = '>'
                    y = instr.y - 1
                else
                    comp = '<'
                    y = instr.y + 1
                end
                local nextrange = eval(range, comp, y)
                if nextrange then
                    nextranges[#nextranges + 1] = nextrange
                end
            end
        end

        local bounds = {}
        for _, range in ipairs(nextranges) do
            bounds[#bounds + 1] = range.lo
            bounds[#bounds + 1] = range.hi + 1
        end
        table.sort(bounds)

        ranges = {}
        for i = 1, #bounds - 1 do
            if bounds[i] == bounds[i + 1] then goto continue end
            local range = { lo = bounds[i], hi = bounds[i + 1] - 1, count = 0 }
            for _, nextrange in ipairs(nextranges) do
                if range.lo >= nextrange.lo and range.hi <= nextrange.hi then
                    range.count = range.count + nextrange.count
                end
            end
            if range.count > 0 then
                if #ranges > 0 and
                    ranges[#ranges].hi + 1 == range.lo and
                    ranges[#ranges].count == range.count then

                    ranges[#ranges].hi = range.hi
                else
                    ranges[#ranges + 1] = range
                end
            end
            ::continue::
        end

    end

    local count = 0
    for _, range in ipairs(ranges) do
        if range.lo <= 2026 and 2026 <= range.hi then count = range.count end
        --print(("%d %d %d"):format(range.lo, range.hi, range.count))
    end
    return count
end

local input = io.open("day11.txt")
local instrs = {}

for line in input:lines() do
    local arith, x, comp, y = line:match("acc = acc (%p) (-?%d+)")
    if not arith then
        x, arith, comp, y = line:match("acc = (-?%d+) (%p) acc")
    end
    local comp, y = line:match("if acc (%p) (-?%d+)")
    assert(arith and x)
    instrs[#instrs + 1] = { x = tonumber(x), y = tonumber(y), arith = arith, comp = comp, line = line }
end

print(solve1(instrs))
print(solve2(instrs))
