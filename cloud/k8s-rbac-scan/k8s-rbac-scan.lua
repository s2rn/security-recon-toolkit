local path = arg[1]
if not path then
    io.stderr:write("usage: k8s-rbac-scan.lua <role.yaml>\n")
    os.exit(1)
end

local f = io.open(path, "r")
if not f then
    io.stderr:write("cannot open " .. path .. "\n")
    os.exit(1)
end

local lines = {}
for line in f:lines() do table.insert(lines, line) end
f:close()

local findings = 0
local i = 1
while i <= #lines do
    local line = lines[i]
    if line:match("^%-%s*apiGroups:") then
        local block = {}
        local j = i
        while j <= #lines and (j == i or lines[j]:match("^%s+%S") or lines[j] == "") do
            table.insert(block, lines[j])
            j = j + 1
            if lines[j] and lines[j]:match("^%-%s*apiGroups:") then break end
        end
        local blockText = table.concat(block, " ")

        local hasWildcardResource = blockText:match('resources:%s*%["%*"%]') or blockText:match("resources:%s*%['%*'%]")
        local hasWildcardVerb = blockText:match('verbs:%s*%["%*"%]') or blockText:match("verbs:%s*%['%*'%]")
        local touchesSecrets = blockText:match('"secrets"') or blockText:match("'secrets'")

        if hasWildcardResource and hasWildcardVerb then
            print("CRITICAL: rule at line " .. i .. " grants '*' verb on '*' resources (cluster-admin-equivalent)")
            findings = findings + 1
        elseif hasWildcardVerb then
            print("HIGH: rule at line " .. i .. " grants '*' verb")
            findings = findings + 1
        end
        if touchesSecrets then
            print("NOTE: rule at line " .. i .. " grants access to 'secrets' -- review scope carefully")
            findings = findings + 1
        end
        i = j
    else
        i = i + 1
    end
end

print(findings .. " finding(s)")
