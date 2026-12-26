local weakTypes = {
    ["ssh-dss"] = "DSA is deprecated and considered weak",
    ["ssh-rsa"] = "legacy type string, check key size separately",
    ["ecdsa-sha2-nistp256"] = "NIST curve ECDSA, acceptable but some orgs disallow",
    ["ecdsa-sha2-nistp384"] = "NIST curve ECDSA, acceptable but some orgs disallow",
    ["ecdsa-sha2-nistp521"] = "NIST curve ECDSA, acceptable but some orgs disallow",
}

local path = arg[1]
if not path then
    io.stderr:write("usage: sshkeyaudit.lua <authorized_keys-file>\n")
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
        local keyType, comment = trimmed:match("^(%S+)%s+%S+%s*(.-)$")
        if keyType then
            local note = weakTypes[keyType]
            if note then
                print(string.format("line %d [%s] %s -- %s", lineNo, keyType, comment, note))
            else
                print(string.format("line %d [%s] %s -- ok", lineNo, keyType, comment))
            end
        end
    end
end
f:close()
