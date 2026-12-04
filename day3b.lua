#!/usr/bin/env lua

local map = {}
local function lookup(x, y) return map[y] and map[y][x] end
local tree = ("#"):byte()

local file = io.open("day3.txt")
for line in file:lines() do
  map[#map + 1] = table.pack(line:byte(1, #line))
end

local mapSize = #map
local count1, count2 = 0, 0
-- pick top left coordinate
for topLeftY = 1, mapSize - 1 do
  for topLeftX = 1, mapSize - 1 do
    if lookup(topLeftX, topLeftY) == tree then
      -- pick top right coordinate
      for topRightY = topLeftY, mapSize do
        for topRightX = topLeftX + 1, mapSize do
          if lookup(topRightX, topRightY) == tree then
            -- calculate bottom left and bottom right coordinates
            local deltaX, deltaY = topRightX - topLeftX, topRightY - topLeftY
            local botLeftX,  botLeftY  = topLeftX - deltaY, topLeftY + deltaX
            local botRightX, botRightY = botLeftX + deltaX, botLeftY + deltaY
            if lookup(botLeftX,  botLeftY ) == tree and 
               lookup(botRightX, botRightY) == tree then
                -- increment square counts
                if topLeftY == topRightY then
                  count1 = count1 + 1
                end
                count2 = count2 + 1
            end
          end
        end
      end
    end
  end
end

print(count1, count2)
