local function loadConfig(path)
    local cfg = {}
    local order = {}
    local f = io.open(path, "r")
    if not f then
        io.stderr:write("cannot open " .. path .. "\n")
        os.exit(1)
    end
    for line in f:lines() do
        line = line:match("^%s*(.-)%s*$")
        if line ~= "" and not line:match("^#") then
            local key, value = line:match("^(%S+)%s+(.+)$")
            if key then
                cfg[key] = value
                table.insert(order, key)
            end
        end
    end
    f:close()
    return cfg, order
end

local oldPath = arg[1]
local newPath = arg[2]
if not oldPath or not newPath then
    io.stderr:write("usage: configdiff.lua <old.conf> <new.conf>\n")
    os.exit(1)
end

local oldCfg, oldOrder = loadConfig(oldPath)
local newCfg, newOrder = loadConfig(newPath)

local seen = {}
for _, key in ipairs(oldOrder) do
    if not seen[key] then
        seen[key] = true
        local oldVal = oldCfg[key]
        local newVal = newCfg[key]
        if newVal == nil then
            print("removed: " .. key .. " (" .. oldVal .. ")")
        elseif newVal ~= oldVal then
            print("changed: " .. key .. " (" .. oldVal .. " -> " .. newVal .. ")")
        end
    end
end

for _, key in ipairs(newOrder) do
    if oldCfg[key] == nil then
        print("added: " .. key .. " (" .. newCfg[key] .. ")")
    end
end
