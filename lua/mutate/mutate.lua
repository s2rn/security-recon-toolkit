local suffixes = {"", "1", "12", "123", "01", "2024", "2025", "2026", "!", "@"}

local function mutate(word)
    local out = {}
    for _, s in ipairs(suffixes) do
        table.insert(out, word .. s)
        table.insert(out, word:sub(1,1):upper() .. word:sub(2) .. s)
    end
    return out
end

local path = arg[1]
if not path then
    io.stderr:write("usage: mutate.lua <wordlist>\n")
    os.exit(1)
end

local f = io.open(path, "r")
if not f then
    io.stderr:write("cannot open " .. path .. "\n")
    os.exit(1)
end

local seen = {}
for line in f:lines() do
    line = line:match("^%s*(.-)%s*$")
    if line ~= "" then
        for _, m in ipairs(mutate(line)) do
            if not seen[m] then
                seen[m] = true
                print(m)
            end
        end
    end
end
f:close()
