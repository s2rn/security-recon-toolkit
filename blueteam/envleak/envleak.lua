local patterns = {
    "console%.log%([^)]*process%.env",
    "print%([^)]*os%.environ",
    "print%([^)]*os%.getenv",
    "fmt%.Print[^(]*%([^)]*os%.Getenv",
    "echo%s+%$[A-Z_]+",
    "System%.out%.print[^(]*%(.*getenv",
    "log%.[a-zA-Z]+%([^)]*process%.env",
}

local dir = arg[1]
if not dir then
    io.stderr:write("usage: envleak.lua <source-directory>\n")
    os.exit(1)
end

local handle = io.popen("find '" .. dir .. "' -type f \\( -name '*.js' -o -name '*.py' -o -name '*.go' -o -name '*.java' -o -name '*.sh' \\) 2>/dev/null")

local found = 0
for path in handle:lines() do
    local f = io.open(path, "r")
    if f then
        local lineNo = 0
        for line in f:lines() do
            lineNo = lineNo + 1
            for _, pattern in ipairs(patterns) do
                if line:match(pattern) then
                    print(string.format("%s:%d: %s", path, lineNo, line:match("^%s*(.-)%s*$")))
                    found = found + 1
                    break
                end
            end
        end
        f:close()
    end
end
handle:close()

print(found .. " potential environment-variable logging statement(s) found")
