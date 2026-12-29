local checks = {
    {pattern = ":latest", severity = "medium", message = "uses the :latest tag, which is not reproducible/pinned"},
    {pattern = "^ADD%s+https?://", severity = "high", message = "ADD from a remote URL (fetches and extracts without verification)"},
    {pattern = "^USER%s+root%s*$", severity = "high", message = "explicitly runs as root"},
    {pattern = "chmod%s+777", severity = "high", message = "chmod 777 grants world-writable/executable permissions"},
    {pattern = "ENV%s+[%a_]*[Kk][Ee][Yy][%a_]*%s*=%S", severity = "critical", message = "hardcoded secret-looking value in ENV (variable name contains KEY)"},
    {pattern = "ENV%s+%u[%u_]*PASSWORD%s*=", severity = "critical", message = "hardcoded password in ENV"},
    {pattern = "EXPOSE%s+22", severity = "low", message = "exposes SSH port 22 from the container"},
}

local path = arg[1]
if not path then
    io.stderr:write("usage: dockerscan.lua <Dockerfile>\n")
    os.exit(1)
end

local f = io.open(path, "r")
if not f then
    io.stderr:write("cannot open " .. path .. "\n")
    os.exit(1)
end

local lineNo = 0
local hasUser = false
local found = 0

for line in f:lines() do
    lineNo = lineNo + 1
    if line:match("^USER%s+") then hasUser = true end
    for _, check in ipairs(checks) do
        if line:match(check.pattern) then
            print(string.format("[%s] line %d: %s", check.severity, lineNo, check.message))
            found = found + 1
        end
    end
end
f:close()

if not hasUser then
    print("[high] no USER instruction found -- container will run as root by default")
    found = found + 1
end

print(found .. " finding(s)")
