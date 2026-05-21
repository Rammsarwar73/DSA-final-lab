#pragma once
#include <string>
#include <vector>
#include <sstream>
#include <cctype>

namespace json {

// ── Builders ──────────────────────────────────────────────────────────────────

inline std::string str(const std::string& s) {
    std::string out = "\"";
    for (char c : s) {
        if      (c == '"')  out += "\\\"";
        else if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else if (c == '\t') out += "\\t";
        else                out += c;
    }
    out += "\"";
    return out;
}

inline std::string num(int n) {
    return std::to_string(n);
}

inline std::string num(double d) {
    std::ostringstream oss;
    oss << d;
    return oss.str();
}

inline std::string boolean(bool b) {
    return b ? "true" : "false";
}

inline std::string object(const std::vector<std::pair<std::string, std::string>>& fields) {
    std::string out = "{";
    for (size_t i = 0; i < fields.size(); ++i) {
        if (i > 0) out += ",";
        out += "\"" + fields[i].first + "\":" + fields[i].second;
    }
    out += "}";
    return out;
}

inline std::string array(const std::vector<std::string>& items) {
    std::string out = "[";
    for (size_t i = 0; i < items.size(); ++i) {
        if (i > 0) out += ",";
        out += items[i];
    }
    out += "]";
    return out;
}

// ── Extractors (for parsing POST body) ───────────────────────────────────────

inline std::string extract_string(const std::string& body, const std::string& key) {
    std::string search = "\"" + key + "\"";
    auto pos = body.find(search);
    if (pos == std::string::npos) return "";
    pos += search.size();
    while (pos < body.size() && (body[pos] == ':' || body[pos] == ' ')) ++pos;
    if (pos >= body.size() || body[pos] != '"') return "";
    ++pos; // skip opening quote
    std::string result;
    while (pos < body.size() && body[pos] != '"') {
        if (body[pos] == '\\' && pos + 1 < body.size()) {
            ++pos;
            if      (body[pos] == '"')  result += '"';
            else if (body[pos] == '\\') result += '\\';
            else if (body[pos] == 'n')  result += '\n';
            else                        result += body[pos];
        } else {
            result += body[pos];
        }
        ++pos;
    }
    return result;
}

inline int extract_int(const std::string& body, const std::string& key) {
    std::string search = "\"" + key + "\"";
    auto pos = body.find(search);
    if (pos == std::string::npos) return 0;
    pos += search.size();
    while (pos < body.size() && (body[pos] == ':' || body[pos] == ' ')) ++pos;
    if (pos >= body.size()) return 0;
    std::string numstr;
    if (body[pos] == '-') { numstr += '-'; ++pos; }
    while (pos < body.size() && std::isdigit(static_cast<unsigned char>(body[pos])))
        numstr += body[pos++];
    return numstr.empty() || numstr == "-" ? 0 : std::stoi(numstr);
}

inline double extract_double(const std::string& body, const std::string& key) {
    std::string search = "\"" + key + "\"";
    auto pos = body.find(search);
    if (pos == std::string::npos) return 0.0;
    pos += search.size();
    while (pos < body.size() && (body[pos] == ':' || body[pos] == ' ')) ++pos;
    if (pos >= body.size()) return 0.0;
    std::string numstr;
    if (body[pos] == '-') { numstr += '-'; ++pos; }
    while (pos < body.size() &&
           (std::isdigit(static_cast<unsigned char>(body[pos])) || body[pos] == '.'))
        numstr += body[pos++];
    return numstr.empty() || numstr == "-" ? 0.0 : std::stod(numstr);
}

} // namespace json
