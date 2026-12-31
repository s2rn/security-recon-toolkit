local knownGood = {
    ["8.8.8.8"] = "Google Public DNS",
    ["8.8.4.4"] = "Google Public DNS",
    ["1.1.1.1"] = "Cloudflare DNS",
    ["1.0.0.1"] = "Cloudflare DNS",
    ["9.9.9.9"] = "Quad9",
}

local path = arg[1] or "/etc/resolv.conf"

local f = io.open(path, "r")
if not f then
    io.stderr:write("cannot open " .. path .. "\n")
    os.exit(1)
end

local count = 0
local flagged = 0
for line in f:lines() do
    local trimmed = line:match("^%s*(.-)%s*$")
    local ip = trimmed:match("^nameserver%s+([%d%.]+)")
    if ip then
        count = count + 1
        local known = knownGood[ip]
        if known then
            print(ip .. "  (" .. known .. ")")
        else
            print(ip .. "  UNRECOGNIZED -- verify this is an expected/trusted resolver")
            flagged = flagged + 1
        end
    end
end
f:close()

print(count .. " nameserver(s) checked, " .. flagged .. " unrecognized")
