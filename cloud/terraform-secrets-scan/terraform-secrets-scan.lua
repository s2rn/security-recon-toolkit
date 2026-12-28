local patterns = {
    {name = "access_key", pattern = "access_key%s*=%s*\"([^\"]+)\""},
    {name = "secret_key", pattern = "secret_key%s*=%s*\"([^\"]+)\""},
    {name = "password", pattern = "password%s*=%s*\"([^\"]+)\""},
    {name = "api_key", pattern = "api_key%s*=%s*\"([^\"]+)\""},
    {name = "token", pattern = "[^_]token%s*=%s*\"([^\"]+)\""},
    {name = "private_key", pattern = "private_key%s*=%s*\"([^\"]+)\""},
}

local path = arg[1]
if not path then
    io.stderr:write("usage: terraform-secrets-scan.lua <file.tf>\n")
    os.exit(1)
end

local f = io.open(path, "r")
if not f then
    io.stderr:write("cannot open " .. path .. "\n")
    os.exit(1)
end

local lineNo = 0
local found = 0
for line in f:lines() do
    lineNo = lineNo + 1
    for _, p in ipairs(patterns) do
        local value = line:match(p.pattern)
        if value and not value:match("^%$%{") and not value:match("^var%.") then
            print(string.format("line %d: hardcoded %s = \"%s\"", lineNo, p.name, value))
            found = found + 1
        end
    end
end
f:close()

print(found .. " potential hardcoded secret(s) found")
