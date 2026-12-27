local countryCodes = {
    ["62"] = "Indonesia",
    ["1"] = "USA/Canada",
    ["44"] = "United Kingdom",
    ["91"] = "India",
    ["81"] = "Japan",
    ["49"] = "Germany",
    ["33"] = "France",
    ["61"] = "Australia",
    ["65"] = "Singapore",
    ["60"] = "Malaysia",
    ["86"] = "China",
}

local function normalize(raw)
    local digits = raw:gsub("%D", "")
    if digits:sub(1, 1) == "0" then
        digits = digits:sub(2)
    end
    return digits
end

local raw = arg[1]
local assumedCountry = arg[2]

if not raw then
    io.stderr:write("usage: phonefmt.lua <number> [assumed-country-code-if-no-plus]\n")
    os.exit(1)
end

local hasPlus = raw:match("^%s*%+")
local digits = normalize(raw)

local matchedCode, matchedCountry

if hasPlus then
    for code, country in pairs(countryCodes) do
        if digits:sub(1, #code) == code then
            if not matchedCode or #code > #matchedCode then
                matchedCode, matchedCountry = code, country
            end
        end
    end
elseif assumedCountry then
    matchedCode = assumedCountry
    matchedCountry = countryCodes[assumedCountry] or "unknown"
    digits = assumedCountry .. digits
end

print("digits only: " .. digits)
if matchedCode then
    local national = digits:sub(#matchedCode + 1)
    print("country code: +" .. matchedCode .. " (" .. matchedCountry .. ")")
    print("national number: " .. national)
    print("e164: +" .. digits)
else
    print("country code: unknown (pass a leading + or an assumed country code)")
end
