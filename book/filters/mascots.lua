local MASCOTS = { "romanesco", "broccoli", "cauliflower" }
local MOMENTS = { "talk", "questions", "pencil", "think", "recap" }

local function load_labels()
  local file = assert(io.open(pandoc.path.join({ quarto.project.directory, "labels.json" })))
  local labels = quarto.json.decode(file:read("a"))
  file:close()
  return labels
end

local labels = load_labels()

local function add_label(el, name, class)
  el.content:insert(1, pandoc.Div(pandoc.Plain(labels[name]), { class = class }))
  el.attributes.role = "note"
  return el
end

local function speech_bubbles(el)
  local speakers, count = {}, 0
  return el.content:map(function(block)
    local name = block.t == "Para" and block.content[1]
    assert(name and name.t == "Strong", "In a talk, every paragraph starts with the **name** of the speaker")
    local who = pandoc.utils.stringify(name)
    if not speakers[who] then
      count = count + 1
      speakers[who] = count
    end
    return pandoc.Div(block, { class = "bubble speaker-" .. speakers[who] })
  end)
end

return {
  {
    Div = function(el)
      if el.classes:includes("danger") then return add_label(el, "danger", "danger-label") end
      if el.classes:includes("mascot") then
        for _, name in ipairs(MASCOTS) do
          if el.classes:includes(name) then return add_label(el, name, "mascot-label") end
        end
        error("A mascot needs a name: romanesco, broccoli, or cauliflower")
      end
      for _, name in ipairs(MOMENTS) do
        if el.classes:includes(name) then
          if name == "talk" then el.content = speech_bubbles(el) end
          el.classes:insert("moment")
          return add_label(el, name, "moment-label")
        end
      end
    end,
  },
}
