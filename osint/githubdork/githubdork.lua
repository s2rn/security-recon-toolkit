local target = arg[1]
if not target then
    io.stderr:write("usage: githubdork.lua <org-or-company-name>\n")
    os.exit(1)
end

local dorkTemplates = {
    'org:%s "password"',
    'org:%s "api_key"',
    'org:%s "secret_key"',
    'org:%s "BEGIN RSA PRIVATE KEY"',
    'org:%s "BEGIN OPENSSH PRIVATE KEY"',
    'org:%s filename:.env',
    'org:%s filename:id_rsa',
    'org:%s filename:credentials',
    '"%s.com" "AKIA"',
    '"%s" "DATABASE_URL="',
}

local function urlEncode(s)
    return (s:gsub("([^%w%-%.%_%~])", function(c)
        return string.format("%%%02X", string.byte(c))
    end))
end

print("GitHub code search URLs for " .. target .. ":")
for _, template in ipairs(dorkTemplates) do
    local query = string.format(template, target)
    local url = "https://github.com/search?q=" .. urlEncode(query) .. "&type=code"
    print(url)
end
