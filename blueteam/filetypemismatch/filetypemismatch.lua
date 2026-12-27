local signatures = {
    {ext = "png", magic = "\137\080\078\071"},
    {ext = "jpg", magic = "\255\216\255"},
    {ext = "jpeg", magic = "\255\216\255"},
    {ext = "gif", magic = "GIF8"},
    {ext = "pdf", magic = "%PDF"},
    {ext = "zip", magic = "PK\003\004"},
    {ext = "docx", magic = "PK\003\004"},
    {ext = "xlsx", magic = "PK\003\004"},
    {ext = "exe", magic = "MZ"},
    {ext = "elf", magic = "\127ELF"},
    {ext = "gz", magic = "\031\139"},
}

local function detectByMagic(path)
    local f = io.open(path, "rb")
    if not f then return nil end
    local head = f:read(8) or ""
    f:close()
    for _, sig in ipairs(signatures) do
        if head:sub(1, #sig.magic) == sig.magic then
            return sig.ext
        end
    end
    return nil
end

local function extOf(path)
    return path:match("%.([^.%/]+)$")
end

local dir = arg[1]
if not dir then
    io.stderr:write("usage: filetypemismatch.lua <directory>\n")
    os.exit(1)
end

local handle = io.popen("find '" .. dir .. "' -type f 2>/dev/null")
for path in handle:lines() do
    local claimedExt = extOf(path)
    local actualExt = detectByMagic(path)
    if claimedExt and actualExt and claimedExt:lower() ~= actualExt:lower() then
        print(string.format("MISMATCH: %s claims .%s but magic bytes say .%s", path, claimedExt, actualExt))
    end
end
handle:close()
