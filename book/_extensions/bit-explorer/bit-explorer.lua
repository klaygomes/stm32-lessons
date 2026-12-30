local CONTAINERS = { Meta = true, table = true, List = true }

local function plain(value)
  if CONTAINERS[pandoc.utils.type(value)] then
    local result = {}
    for key, item in pairs(value) do result[key] = plain(item) end
    return result
  end
  return pandoc.utils.stringify(value)
end

local function read_registers()
  local file = io.open(pandoc.path.join({ quarto.project.directory, "registers.yml" }))
  if not file then return {} end
  local meta = pandoc.read("---\n" .. file:read("a") .. "\n---\n").meta
  file:close()
  local data = plain(meta)
  local manual = io.open(pandoc.path.join({ quarto.project.directory, "manual.json" }))
  if not manual then return data end
  local sections = quarto.json.decode(manual:read("a"))
  manual:close()
  for name, register in pairs(data.registers or {}) do
    if register.manual then
      local section = assert(sections[register.manual], "ST's manual has no section " .. register.manual .. " (" .. name .. ")")
      local url = string.format("https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=%d", section.page)
      register.manual = { page = section.page, title = section.title, url = url }
    end
  end
  return data
end

function Pandoc(doc)
  if not quarto.doc.is_format("html") then return nil end
  quarto.doc.add_html_dependency({
    name = "bit-explorer",
    version = "1.0.0",
    scripts = { { path = "bit-explorer.js", afterBody = true } },
    stylesheets = { "bit-explorer.css" },
  })
  doc.blocks:insert(pandoc.RawBlock("html",
    '<script type="application/json" id="bit-registers">' .. quarto.json.encode(read_registers()) .. "</script>"))
  return doc
end
