local suspiciousPatterns = {
    "curl.-|%s*sh",
    "wget.-|%s*sh",
    "/tmp/",
    "%.hidden",
    "base64 %-d",
    "nc %-e",
}

local path = arg[1]
if not path then
    io.stderr:write("usage: cronaudit.lua <crontab-file>\n")
    os.exit(1)
end

local f = io.open(path, "r")
if not f then
    io.stderr:write("cannot open " .. path .. "\n")
    os.exit(1)
end

local lineNo = 0
for line in f:lines() do
    lineNo = lineNo + 1
    local trimmed = line:match("^%s*(.-)%s*$")
    if trimmed ~= "" and not trimmed:match("^#") then
        local user = trimmed:match("^%S+%s+%S+%s+%S+%s+%S+%s+%S+%s+(%S+)")
        local flags = {}

        if user == "root" then
            table.insert(flags, "runs as root")
        end

        for _, pattern in ipairs(suspiciousPatterns) do
            if trimmed:match(pattern) then
                table.insert(flags, "matches: " .. pattern)
            end
        end

        if #flags > 0 then
            print(string.format("line %d: %s", lineNo, trimmed))
            for _, flag in ipairs(flags) do
                print("  - " .. flag)
            end
        end
    end
end
f:close()
