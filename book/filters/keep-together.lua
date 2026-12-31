-- Keeps a number beside its unit, and lets table columns take the width they need. See STYLE.md.
local UNITS = {}
for unit in ("Hz kHz MHz V mV mA µA μA A Ω kΩ MΩ ms µs μs ns s bit bits byte bytes KB MB GB Kbit Mbit baud °C % dB mm cm pF nF µF μF"):gmatch("%S+") do
  UNITS[unit] = true
end

local function unit_of(inline)
  if inline.t ~= "Str" then return nil end
  return UNITS[inline.text:match("^(.-)[%.,;:!%?%)”’]*$")]
end

local function keep(inlines)
  local out = pandoc.List()
  local i = 1
  while i <= #inlines do
    local number, gap, unit = inlines[i], inlines[i + 1], inlines[i + 2]
    local pair = number.t == "Str" and number.text:match("%d$") and gap and unit
      and (gap.t == "Space" or gap.t == "SoftBreak") and unit_of(unit)
    if pair then
      out:insert(pandoc.Span({ number, pandoc.Space(), unit }, pandoc.Attr("", { "unit" })))
      i = i + 3
    else
      out:insert(number)
      i = i + 1
    end
  end
  return out
end

local function natural_columns(tbl)
  for index, spec in ipairs(tbl.colspecs) do
    tbl.colspecs[index] = { spec[1], nil }
  end
  return tbl
end

return { { Inlines = keep, Table = natural_columns } }
