local socket = require("socket")

local host = arg[1]
local port = tonumber(arg[2]) or 22

if not host then
    io.stderr:write("usage: sshbanner.lua <host> [port]\n")
    io.stderr:write("note: reads the SSH banner only, no authentication is attempted\n")
    os.exit(1)
end

local tcp = socket.tcp()
tcp:settimeout(5)
local ok, err = tcp:connect(host, port)
if not ok then
    io.stderr:write("connection failed: " .. tostring(err) .. "\n")
    os.exit(1)
end

local line, recvErr = tcp:receive("*l")
tcp:close()

if not line then
    io.stderr:write("no banner received: " .. tostring(recvErr) .. "\n")
    os.exit(1)
end

print("banner: " .. line)
local product = line:match("^SSH%-[%d%.]+%-(%S+)")
if product then
    print("product/version: " .. product)
end
