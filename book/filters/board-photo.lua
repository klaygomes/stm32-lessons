local WIDTH, HEIGHT = 1267, 994
local PAD, RING = 14, 7
local MARGIN = 12

local function load_spots()
  local file = assert(io.open(pandoc.path.join({ quarto.project.directory, "diagrams", "_board-map.qmd" })))
  local source = file:read("a")
  file:close()
  local spots = {}
  for number, name, areas in source:gmatch('<g data%-spot="(%d+)" data%-group="%w+" tabindex="0" role="button" aria%-label="([^"]+)">(.-)</g>') do
    local boxes = {}
    for x, y, w, h in areas:gmatch('x="([%d.]+)" y="([%d.]+)" width="([%d.]+)" height="([%d.]+)"') do
      boxes[#boxes + 1] = { x = tonumber(x), y = tonumber(y), w = tonumber(w), h = tonumber(h) }
    end
    spots[number] = { name = name, boxes = boxes }
  end
  return spots
end

local function touches(a, b)
  local reach = 2 * PAD
  return a.x < b.x + b.w + reach and b.x < a.x + a.w + reach and a.y < b.y + b.h + reach and b.y < a.y + a.h + reach
end

local function is_near(part, other)
  for _, a in ipairs(part.boxes) do
    for _, b in ipairs(other.boxes) do
      if touches(a, b) then return true end
    end
  end
  return false
end

local function in_groups(parts)
  local ordered, used = {}, {}
  local function follow(index)
    if used[index] then return end
    used[index] = true
    ordered[#ordered + 1] = parts[index]
    for other = 1, #parts do
      if is_near(parts[index], parts[other]) then follow(other) end
    end
  end
  for index = 1, #parts do follow(index) end
  return ordered
end

local function rectangles(parts, grow)
  local result = {}
  for _, part in ipairs(parts) do
    for _, box in ipairs(part.boxes) do
      result[#result + 1] = string.format('<rect x="%g" y="%g" width="%g" height="%g" rx="%g" />',
        box.x - grow, box.y - grow, box.w + 2 * grow, box.h + 2 * grow, grow)
    end
  end
  return table.concat(result)
end

local function badge_position(box, taken)
  local corners = { { box.x, box.y }, { box.x + box.w, box.y }, { box.x, box.y + box.h }, { box.x + box.w, box.y + box.h } }
  local best, best_distance
  for _, corner in ipairs(corners) do
    local nearest = 90
    for _, other in ipairs(taken) do
      nearest = math.min(nearest, math.sqrt((corner[1] - other[1]) ^ 2 + (corner[2] - other[2]) ^ 2))
    end
    if not best or nearest > best_distance then best, best_distance = corner, nearest end
  end
  return best
end

local spots

local function photo(show)
  spots = spots or load_spots()
  local parts = {}
  for number in show:gmatch("%d+") do
    parts[#parts + 1] = assert(spots[number], "The board map has no spot " .. number)
  end
  parts = in_groups(parts)

  local badges, items, taken = {}, {}, {}
  for number, part in ipairs(parts) do
    local at = badge_position(part.boxes[1], taken)
    taken[#taken + 1] = at
    badges[#badges + 1] = string.format('<g class="badge" data-number="%d"><circle cx="%g" cy="%g" /><text x="%g" y="%g" text-anchor="middle" dominant-baseline="central">%d</text></g>',
      number, at[1], at[2], at[1], at[2], number)
    items[#items + 1] = string.format('<li data-number="%d"><b>%d</b>%s</li>', number, number, part.name)
  end

  local id = "photo-" .. show:gsub("%D+", "-")
  local frame = string.format('x="%d" y="%d" width="%d" height="%d"', -MARGIN, -MARGIN, WIDTH + 2 * MARGIN, HEIGHT + 2 * MARGIN)
  return string.format([[<svg viewBox="%d %d %d %d" aria-hidden="true">
<defs><mask id="%s" maskUnits="userSpaceOnUse" %s><rect %s fill="#fff" /><g fill="#000">%s</g></mask></defs>
<image href="%s/art/z500.webp" width="%d" height="%d" />
<g mask="url(#%s)"><rect %s fill="#12031f" opacity="0.68" /><g fill="#fad30b">%s</g></g>
%s</svg>
<ol class="photo-list">%s</ol>]],
    -MARGIN, -MARGIN, WIDTH + 2 * MARGIN, HEIGHT + 2 * MARGIN, id, frame, frame, rectangles(parts, PAD),
    quarto.project.offset or ".", WIDTH, HEIGHT, id, frame, rectangles(parts, PAD + RING), table.concat(badges), table.concat(items))
end

return {
  {
    Div = function(el)
      if not el.classes:includes("board-photo") or not quarto.doc.is_format("html") then return nil end
      local show = assert(el.attributes.show, "board-photo needs show")
      return pandoc.RawBlock("html", '<board-photo class="board-photo">' .. photo(show) .. "</board-photo>")
    end,
  },
}
