local function rotate(text, n, alphabetSize)
    local out = {}
    for i = 1, #text do
        local b = string.byte(text, i)
        if b >= 65 and b <= 90 then
            b = ((b - 65 + n) % 26) + 65
        elseif b >= 97 and b <= 122 then
            b = ((b - 97 + n) % 26) + 97
        elseif alphabetSize == 94 and b >= 33 and b <= 126 then
            b = ((b - 33 + n) % 94) + 33
        end
        table.insert(out, string.char(b))
    end
    return table.concat(out)
end

local mode = arg[1]
local text = arg[2]

if not mode or not text then
    io.stderr:write("usage: rotcrypt.lua <rot13|rot47|rotN> <text>\n")
    os.exit(1)
end

if mode == "rot13" then
    print(rotate(text, 13, 26))
elseif mode == "rot47" then
    print(rotate(text, 47, 94))
elseif mode:match("^rot%d+$") then
    local n = tonumber(mode:match("%d+"))
    print(rotate(text, n, 26))
else
    io.stderr:write("unknown mode: " .. mode .. "\n")
    os.exit(1)
end
