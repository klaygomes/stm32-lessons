local SAYS = { romanesco = "Keep in mind", broccoli = "Not working?", cauliflower = "This can wait" }

return {
  {
    Div = function(el)
      if el.classes:includes("danger") then
        el.content:insert(1, pandoc.Div(pandoc.Plain("Careful, this can break things"), { class = "danger-label" }))
        el.attributes.role = "note"
        return el
      end
      if not el.classes:includes("mascot") then return nil end
      for name, label in pairs(SAYS) do
        if el.classes:includes(name) then
          el.content:insert(1, pandoc.Div(pandoc.Plain(label), { class = "mascot-label" }))
          el.attributes.role = "note"
          return el
        end
      end
      error("A mascot needs a name: romanesco, broccoli, or cauliflower")
    end,
  },
}
