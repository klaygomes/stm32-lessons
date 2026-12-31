local function read(...)
  local file = io.open(pandoc.path.join({ quarto.project.directory, ... }))
  if not file then return nil end
  local text = file:read("a")
  file:close()
  return text
end

local LED = [[<svg class="files-led" viewBox="0 0 40 52" aria-hidden="true" focusable="false">
<g class="rays"><path d="M20 2v5M6.5 7.5l3.4 3.7M33.5 7.5l-3.4 3.7M1.5 20h4.5M38.5 20h-4.5"/></g>
<path class="legs" d="M16 34v15M24 34v10"/><path class="dome" d="M11 29v-8a9 9 0 0 1 18 0v8z"/><path class="foot" d="M9 29h22v5H9z"/><path class="shine" d="M15 21a5 5 0 0 1 4-4.9"/></svg>]]

local function download(name, text, state)
  local words = pandoc.Span({
    pandoc.Span(text, { class = "files-label" }),
    pandoc.Space(),
    pandoc.Span(name, { class = "files-name" }),
  }, { class = "files-words" })
  return pandoc.Link({ pandoc.RawInline("html", LED), words }, "../downloads/projects/" .. name, "", { class = state, download = name })
end

function Pandoc(doc)
  local chapter = pandoc.path.split_extension(pandoc.path.filename(quarto.doc.input_file))
  local projects = quarto.json.decode(read("projects.json"))[chapter]
  if not projects then return nil end
  local labels = quarto.json.decode(read("labels.json"))
  local number = chapter:match("^%d+")

  local box = { pandoc.Para({ pandoc.Span(labels["files"], { class = "files-title" }) }) }
  for _, project in ipairs(projects) do
    local stem = number .. "-" .. project.folder
    local row = {}
    if project.copy then
      table.insert(row, download(stem .. "-start.zip", labels["files-start"], "files-off"))
    end
    table.insert(row, download(stem .. "-finished.zip", labels["files-finished"], "files-on"))
    table.insert(box, pandoc.Para(row))
  end

  for place, block in ipairs(doc.blocks) do
    if block.t == "Para" then
      table.insert(doc.blocks, place + 1, pandoc.Div(box, { class = "files" }))
      return doc
    end
  end
  error("project-files: no lead paragraph in " .. chapter)
end
