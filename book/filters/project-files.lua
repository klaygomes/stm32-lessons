local function read(...)
  local file = io.open(pandoc.path.join({ quarto.project.directory, ... }))
  if not file then return nil end
  local text = file:read("a")
  file:close()
  return text
end

local function download(name, text)
  return pandoc.Link(text, "../downloads/projects/" .. name, "", { download = name })
end

local function uses_library(example)
  local makefile = read("..", "examples", example, "Makefile")
  return makefile ~= nil and makefile:find("StdPeriph", 1, true) ~= nil
end

function Pandoc(doc)
  local chapter = pandoc.path.split_extension(pandoc.path.filename(quarto.doc.input_file))
  local projects = quarto.json.decode(read("projects.json"))[chapter]
  if not projects then return nil end
  local labels = quarto.json.decode(read("labels.json"))
  local number = chapter:match("^%d+")

  local box = { pandoc.Para({ pandoc.Span(labels["files"], { class = "files-title" }) }) }
  local needs_conf = false
  for _, project in ipairs(projects) do
    local stem = number .. "-" .. project.folder
    local row = { pandoc.Span(project.folder, { class = "files-folder" }), pandoc.Space() }
    if project.copy then
      table.insert(row, download(stem .. "-start.zip", labels["files-start"]))
      table.insert(row, pandoc.Space())
    end
    table.insert(row, download(stem .. "-finished.zip", labels["files-finished"]))
    table.insert(box, pandoc.Para(row))
    needs_conf = needs_conf or uses_library(project.finished)
  end
  if needs_conf then
    local note = pandoc.read(labels["files-library"], "markdown").blocks[1].content
    table.insert(box, pandoc.Para({ pandoc.Span(note, { class = "files-note" }) }))
  end

  for place, block in ipairs(doc.blocks) do
    if block.t == "Para" then
      table.insert(doc.blocks, place + 1, pandoc.Div(box, { class = "files" }))
      return doc
    end
  end
  error("project-files: no lead paragraph in " .. chapter)
end
