local first = arg[1]
local last = arg[2]
local domain = arg[3]

if not first or not last or not domain then
    io.stderr:write("usage: emailpermute.lua <first> <last> <domain>\n")
    os.exit(1)
end

first = first:lower()
last = last:lower()
local f = first:sub(1,1)
local l = last:sub(1,1)

local patterns = {
    first .. "." .. last,
    first .. last,
    f .. last,
    first .. l,
    last .. "." .. first,
    last .. first,
    first .. "." .. l,
    f .. "." .. last,
    first,
    last,
}

local seen = {}
for _, p in ipairs(patterns) do
    local addr = p .. "@" .. domain
    if not seen[addr] then
        seen[addr] = true
        print(addr)
    end
end
