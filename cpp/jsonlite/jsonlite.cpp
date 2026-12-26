#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct ParseState {
    std::string text;
    size_t pos = 0;
    int maxDepth = 0;
    int currentDepth = 0;
    bool ok = true;
};

static void skipWhitespace(ParseState &st) {
    while (st.pos < st.text.size() && std::isspace((unsigned char)st.text[st.pos])) {
        st.pos++;
    }
}

static void parseValue(ParseState &st);

static void parseString(ParseState &st) {
    if (st.text[st.pos] != '"') {
        st.ok = false;
        return;
    }
    st.pos++;
    while (st.pos < st.text.size() && st.text[st.pos] != '"') {
        if (st.text[st.pos] == '\\') {
            st.pos++;
        }
        st.pos++;
    }
    if (st.pos >= st.text.size()) {
        st.ok = false;
        return;
    }
    st.pos++;
}

static void parseObject(ParseState &st) {
    st.pos++;
    st.currentDepth++;
    st.maxDepth = std::max(st.maxDepth, st.currentDepth);
    skipWhitespace(st);
    if (st.pos < st.text.size() && st.text[st.pos] == '}') {
        st.pos++;
        st.currentDepth--;
        return;
    }
    while (st.ok) {
        skipWhitespace(st);
        parseString(st);
        skipWhitespace(st);
        if (st.pos >= st.text.size() || st.text[st.pos] != ':') {
            st.ok = false;
            return;
        }
        st.pos++;
        skipWhitespace(st);
        parseValue(st);
        skipWhitespace(st);
        if (st.pos < st.text.size() && st.text[st.pos] == ',') {
            st.pos++;
            continue;
        }
        break;
    }
    skipWhitespace(st);
    if (st.pos >= st.text.size() || st.text[st.pos] != '}') {
        st.ok = false;
        return;
    }
    st.pos++;
    st.currentDepth--;
}

static void parseArray(ParseState &st) {
    st.pos++;
    st.currentDepth++;
    st.maxDepth = std::max(st.maxDepth, st.currentDepth);
    skipWhitespace(st);
    if (st.pos < st.text.size() && st.text[st.pos] == ']') {
        st.pos++;
        st.currentDepth--;
        return;
    }
    while (st.ok) {
        skipWhitespace(st);
        parseValue(st);
        skipWhitespace(st);
        if (st.pos < st.text.size() && st.text[st.pos] == ',') {
            st.pos++;
            continue;
        }
        break;
    }
    skipWhitespace(st);
    if (st.pos >= st.text.size() || st.text[st.pos] != ']') {
        st.ok = false;
        return;
    }
    st.pos++;
    st.currentDepth--;
}

static void parseLiteralOrNumber(ParseState &st) {
    size_t start = st.pos;
    while (st.pos < st.text.size() &&
           (std::isalnum((unsigned char)st.text[st.pos]) || st.text[st.pos] == '-' || st.text[st.pos] == '+' || st.text[st.pos] == '.')) {
        st.pos++;
    }
    if (st.pos == start) {
        st.ok = false;
    }
}

static void parseValue(ParseState &st) {
    if (st.pos >= st.text.size()) {
        st.ok = false;
        return;
    }
    char c = st.text[st.pos];
    if (c == '{') {
        parseObject(st);
    } else if (c == '[') {
        parseArray(st);
    } else if (c == '"') {
        parseString(st);
    } else {
        parseLiteralOrNumber(st);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        std::cerr << "usage: " << argv[0] << " <file.json>" << std::endl;
        return 1;
    }

    std::ifstream in(argv[1]);
    if (!in) {
        std::cerr << "cannot open " << argv[1] << std::endl;
        return 1;
    }

    std::stringstream buffer;
    buffer << in.rdbuf();

    ParseState st;
    st.text = buffer.str();

    skipWhitespace(st);
    parseValue(st);
    skipWhitespace(st);

    if (!st.ok || st.pos != st.text.size()) {
        std::cout << "invalid" << std::endl;
        return 1;
    }

    std::cout << "valid" << std::endl;
    std::cout << "max-depth: " << st.maxDepth << std::endl;
    std::cout << "bytes: " << st.text.size() << std::endl;
    return 0;
}
