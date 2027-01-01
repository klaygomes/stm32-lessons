local LONGEST_PHRASE = 4

local function load_labels()
  local file = assert(io.open(pandoc.path.join({ quarto.project.directory, "labels.json" })))
  local labels = quarto.json.decode(file:read("a"))
  file:close()
  return labels
end

local LABELS = load_labels()
local KINDS = { board = true, chip = true, idea = true }

local function load_terms()
  local file = assert(io.open(pandoc.path.join({ quarto.project.directory, "terms.yml" })))
  local meta = pandoc.read("---\n" .. file:read("a") .. "\n---\n").meta
  file:close()
  local terms = {}
  for name, entry in pairs(meta) do
    terms[name] = {
      kind = pandoc.utils.stringify(entry.kind),
      tip = pandoc.utils.stringify(entry.tip),
      formal = entry.formal and pandoc.utils.stringify(entry.formal),
      url = entry.url and pandoc.utils.stringify(entry.url),
      url_label = entry.url_label and pandoc.utils.stringify(entry.url_label),
      section = entry.manual and pandoc.utils.stringify(entry.manual),
    }
    assert(KINDS[terms[name].kind], "terms.yml: unknown kind for " .. name)
  end
  return terms
end

local function load_manual()
  local file = assert(io.open(pandoc.path.join({ quarto.project.directory, "manual.json" })))
  local sections = quarto.json.decode(file:read("a"))
  file:close()
  return sections
end

local terms = load_terms()
local manual = load_manual()
local seen = {}

local function escape(text)
  return (text:gsub("&", "&amp;"):gsub("<", "&lt;"):gsub('"', "&quot;"))
end

local function manual_page(section)
  local found = assert(manual[section], "ST's manual has no section " .. section)
  local url = string.format("https://www.st.com/resource/en/reference_manual/rm0008-stm32f101xx-stm32f102xx-stm32f103xx-stm32f105xx-and-stm32f107xx-advanced-armbased-32bit-mcus-stmicroelectronics.pdf#page=%d", found.page)
  return url, string.format(LABELS.manual, found.page), found.title
end

local function manual_data(section)
  if not section then return "" end
  local url, label, title = manual_page(section)
  return string.format(' data-manual-url="%s" data-manual-label="%s" data-manual-title="%s"', escape(url), escape(label), escape(title))
end

local function link_data(term)
  if term.section or not term.url then return manual_data(term.section) end
  local label = assert(term.url_label, "terms.yml: a url needs a url_label")
  return string.format(' data-manual-url="%s" data-manual-label="%s" data-manual-title="%s"', escape(term.url), escape(label), escape(label))
end

local function formal_data(formal)
  if not formal then return "" end
  return string.format(' data-formal="%s" data-formal-label="%s"', escape(formal), escape(LABELS.formally))
end

local function render(name)
  local term = terms[name]
  local tag = term.kind == "idea" and "span" or "code"
  local tabindex = seen[name] and "-1" or "0"
  seen[name] = true
  return pandoc.RawInline("html", string.format(
    '<%s class="term term-%s" tabindex="%s" data-label="%s" data-tip="%s"%s%s>%s</%s>',
    tag, term.kind, tabindex, LABELS[term.kind], escape(term.tip), formal_data(term.formal), link_data(term), escape(name), tag))
end

local function phrase_at(inlines, start, words)
  local parts = {}
  for offset = 0, (words - 1) * 2 do
    local inline = inlines[start + offset]
    local expected = offset % 2 == 0 and "Str" or "Space"
    if not inline or (inline.t ~= expected and not (expected == "Space" and inline.t == "SoftBreak")) then
      return nil
    end
    parts[#parts + 1] = inline.t == "Str" and inline.text or " "
  end
  return table.concat(parts)
end

local function split(text)
  if terms[text] then return "", text, "" end
  local before, core, after = text:match("^([%(\"“]*)(.-)([%.,;:!%?%)\"”]*)$")
  if core and terms[core] then return before, core, after end
  for _, apostrophe in ipairs({ "'", "’" }) do
    before, core, after = text:match('^([%("“]*)(.-)(' .. apostrophe .. "s.*)$")
    if core and terms[core] then return before, core, after end
  end
end

local function mark(inlines)
  local result, i = pandoc.Inlines({}), 1
  while i <= #inlines do
    local consumed
    for words = LONGEST_PHRASE, 1, -1 do
      local text = phrase_at(inlines, i, words)
      local before, name, after = split(text or "")
      if name then
        if before ~= "" then result:insert(pandoc.Str(before)) end
        result:insert(render(name))
        if after ~= "" then result:insert(pandoc.Str(after)) end
        consumed = words * 2 - 1
        break
      end
    end
    if not consumed then result:insert(inlines[i]) end
    i = i + (consumed or 1)
  end
  return result, true
end

if not quarto.doc.is_format("html") then return {} end

local text_only = {
    traverse = "topdown",
    Header = function(el) return el, false end,
    Div = function(el)
      if el.classes:includes("hidden") or el.identifier:match("^quarto%-") then return el, false end
    end,
    Link = function(el) return el, false end,
    Span = function(el)
      if el.classes:includes("plain") then return el, false end
      if not el.attributes.manual then return nil end
      local url, label, title = manual_page(el.attributes.manual)
      return pandoc.Link(el.content, url, title .. " (" .. label .. ")", { class = "manual-link", target = "_blank" }), false
    end,
    Inlines = mark,
    Code = function(el) if terms[el.text] then return render(el.text) end end,
}

return {
  {
    Pandoc = function(doc)
      doc.blocks = doc.blocks:walk(text_only)
      return doc
    end,
  },
}
