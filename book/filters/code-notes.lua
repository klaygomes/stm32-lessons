local function first_line_with(code, fragment)
  local number = 0
  for line in (code .. "\n"):gmatch("(.-)\n") do
    number = number + 1
    if line:find(fragment, 1, true) then return number end
  end
end

return {
  {
    Div = function(el)
      if not el.classes:includes("code-notes") then return nil end
      local code, notes
      for _, block in ipairs(el.content) do
        if block.t == "CodeBlock" then code = block end
        if block.t == "OrderedList" then notes = block end
      end
      assert(code and notes, "code-notes needs one code block and a numbered list")
      local lines = {}
      for number, item in ipairs(notes.content) do
        local start = item[1].content[1]
        assert(start and start.t == "Code", "Every code note starts with `a piece of the line` it belongs to")
        local line = assert(first_line_with(code.text, start.text), "code-notes: not in the code: " .. start.text)
        lines[number] = line
        item[1].content:remove(1)
        if item[1].content[1] and item[1].content[1].t == "Space" then item[1].content:remove(1) end
      end
      el.attributes["data-lines"] = table.concat(lines, " ")
      return el
    end,
  },
}
