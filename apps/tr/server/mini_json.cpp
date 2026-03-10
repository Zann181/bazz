#include "mini_json.hpp"

#include <cctype>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <sstream>

namespace tr {

namespace {

class Parser {
 public:
  explicit Parser(const std::string& text) : text_(text) {}

  Json ParseRoot() {
    SkipWs();
    Json value = ParseValue();
    SkipWs();
    if (pos_ != text_.size()) {
      throw std::runtime_error("Unexpected trailing JSON characters");
    }
    return value;
  }

 private:
  const std::string& text_;
  size_t pos_ = 0;

  void SkipWs() {
    while (pos_ < text_.size() && std::isspace(static_cast<unsigned char>(text_[pos_]))) {
      ++pos_;
    }
  }

  char Peek() const {
    if (pos_ >= text_.size()) {
      return '\0';
    }
    return text_[pos_];
  }

  char Take() {
    if (pos_ >= text_.size()) {
      throw std::runtime_error("Unexpected end of JSON");
    }
    return text_[pos_++];
  }

  bool Match(const char* lit) {
    size_t i = 0;
    while (lit[i] != '\0') {
      if (pos_ + i >= text_.size() || text_[pos_ + i] != lit[i]) {
        return false;
      }
      ++i;
    }
    pos_ += i;
    return true;
  }

  Json ParseValue() {
    SkipWs();
    const char c = Peek();
    switch (c) {
      case '{': return ParseObject();
      case '[': return ParseArray();
      case '"': return Json(ParseString());
      case 't':
        if (!Match("true")) throw std::runtime_error("Invalid token");
        return Json(true);
      case 'f':
        if (!Match("false")) throw std::runtime_error("Invalid token");
        return Json(false);
      case 'n':
        if (!Match("null")) throw std::runtime_error("Invalid token");
        return Json(nullptr);
      default:
        if (c == '-' || std::isdigit(static_cast<unsigned char>(c))) {
          return Json(ParseNumber());
        }
        throw std::runtime_error("Invalid JSON value");
    }
  }

  Json ParseObject() {
    if (Take() != '{') throw std::runtime_error("Expected '{'");
    Json::Object obj;
    SkipWs();
    if (Peek() == '}') {
      Take();
      return Json(std::move(obj));
    }

    while (true) {
      SkipWs();
      if (Peek() != '"') {
        throw std::runtime_error("Expected object key string");
      }
      std::string key = ParseString();
      SkipWs();
      if (Take() != ':') throw std::runtime_error("Expected ':'");
      SkipWs();
      obj.emplace(std::move(key), ParseValue());
      SkipWs();
      const char delim = Take();
      if (delim == '}') break;
      if (delim != ',') {
        throw std::runtime_error("Expected ',' or '}'");
      }
    }

    return Json(std::move(obj));
  }

  Json ParseArray() {
    if (Take() != '[') throw std::runtime_error("Expected '['");
    Json::Array arr;
    SkipWs();
    if (Peek() == ']') {
      Take();
      return Json(std::move(arr));
    }

    while (true) {
      SkipWs();
      arr.push_back(ParseValue());
      SkipWs();
      const char delim = Take();
      if (delim == ']') break;
      if (delim != ',') {
        throw std::runtime_error("Expected ',' or ']'");
      }
    }

    return Json(std::move(arr));
  }

  std::string ParseString() {
    if (Take() != '"') throw std::runtime_error("Expected string");
    std::string out;

    while (true) {
      if (pos_ >= text_.size()) {
        throw std::runtime_error("Unterminated string");
      }
      char c = Take();
      if (c == '"') {
        break;
      }
      if (c == '\\') {
        if (pos_ >= text_.size()) {
          throw std::runtime_error("Invalid escape");
        }
        char e = Take();
        switch (e) {
          case '"': out.push_back('"'); break;
          case '\\': out.push_back('\\'); break;
          case '/': out.push_back('/'); break;
          case 'b': out.push_back('\b'); break;
          case 'f': out.push_back('\f'); break;
          case 'n': out.push_back('\n'); break;
          case 'r': out.push_back('\r'); break;
          case 't': out.push_back('\t'); break;
          case 'u': {
            if (pos_ + 4 > text_.size()) {
              throw std::runtime_error("Invalid unicode escape");
            }
            const std::string hex = text_.substr(pos_, 4);
            pos_ += 4;
            unsigned int code = 0;
            std::stringstream ss;
            ss << std::hex << hex;
            ss >> code;
            if (code <= 0x7F) {
              out.push_back(static_cast<char>(code));
            } else {
              out.push_back('?');
            }
            break;
          }
          default:
            throw std::runtime_error("Unknown escape sequence");
        }
      } else {
        out.push_back(c);
      }
    }

    return out;
  }

  double ParseNumber() {
    const size_t start = pos_;
    if (Peek() == '-') {
      ++pos_;
    }
    while (std::isdigit(static_cast<unsigned char>(Peek()))) {
      ++pos_;
    }
    if (Peek() == '.') {
      ++pos_;
      while (std::isdigit(static_cast<unsigned char>(Peek()))) {
        ++pos_;
      }
    }
    if (Peek() == 'e' || Peek() == 'E') {
      ++pos_;
      if (Peek() == '+' || Peek() == '-') {
        ++pos_;
      }
      while (std::isdigit(static_cast<unsigned char>(Peek()))) {
        ++pos_;
      }
    }

    const std::string raw = text_.substr(start, pos_ - start);
    char* end_ptr = nullptr;
    const double value = std::strtod(raw.c_str(), &end_ptr);
    if (!end_ptr || *end_ptr != '\0') {
      throw std::runtime_error("Invalid number");
    }
    return value;
  }
};

std::string EscapeString(const std::string& text) {
  std::string out;
  out.reserve(text.size() + 8);

  for (char c : text) {
    switch (c) {
      case '\\': out += "\\\\"; break;
      case '"': out += "\\\""; break;
      case '\n': out += "\\n"; break;
      case '\r': out += "\\r"; break;
      case '\t': out += "\\t"; break;
      default: out.push_back(c); break;
    }
  }

  return out;
}

std::string NumberToString(double v) {
  if (std::isnan(v) || std::isinf(v)) {
    return "0";
  }

  std::ostringstream ss;
  ss.precision(15);
  ss << v;
  std::string out = ss.str();

  if (out.find('.') != std::string::npos) {
    while (!out.empty() && out.back() == '0') out.pop_back();
    if (!out.empty() && out.back() == '.') out.push_back('0');
  }

  return out;
}

}  // namespace

Json::Json() : value_(nullptr) {}
Json::Json(std::nullptr_t) : value_(nullptr) {}
Json::Json(bool v) : value_(v) {}
Json::Json(double v) : value_(v) {}
Json::Json(int v) : value_(static_cast<double>(v)) {}
Json::Json(const std::string& v) : value_(v) {}
Json::Json(std::string&& v) : value_(std::move(v)) {}
Json::Json(const char* v) : value_(std::string(v)) {}
Json::Json(const Object& v) : value_(v) {}
Json::Json(Object&& v) : value_(std::move(v)) {}
Json::Json(const Array& v) : value_(v) {}
Json::Json(Array&& v) : value_(std::move(v)) {}

Json Json::Parse(const std::string& text) {
  Parser p(text);
  return p.ParseRoot();
}

Json Json::MakeObject() {
  return Json(Object{});
}

Json Json::MakeArray() {
  return Json(Array{});
}

bool Json::IsNull() const { return std::holds_alternative<std::nullptr_t>(value_); }
bool Json::IsBool() const { return std::holds_alternative<bool>(value_); }
bool Json::IsNumber() const { return std::holds_alternative<double>(value_); }
bool Json::IsString() const { return std::holds_alternative<std::string>(value_); }
bool Json::IsObject() const { return std::holds_alternative<Object>(value_); }
bool Json::IsArray() const { return std::holds_alternative<Array>(value_); }

bool Json::AsBool() const { return std::get<bool>(value_); }
double Json::AsNumber() const { return std::get<double>(value_); }
const std::string& Json::AsString() const { return std::get<std::string>(value_); }
const Json::Object& Json::AsObject() const { return std::get<Object>(value_); }
const Json::Array& Json::AsArray() const { return std::get<Array>(value_); }

Json::Object& Json::AsObject() { return std::get<Object>(value_); }
Json::Array& Json::AsArray() { return std::get<Array>(value_); }

const Json& Json::At(const std::string& key) const {
  const auto& obj = AsObject();
  auto it = obj.find(key);
  if (it == obj.end()) {
    throw std::out_of_range("Json key not found: " + key);
  }
  return it->second;
}

Json& Json::At(const std::string& key) {
  auto& obj = AsObject();
  auto it = obj.find(key);
  if (it == obj.end()) {
    throw std::out_of_range("Json key not found: " + key);
  }
  return it->second;
}

bool Json::Has(const std::string& key) const {
  if (!IsObject()) return false;
  return AsObject().find(key) != AsObject().end();
}

const Json& Json::At(size_t index) const { return AsArray().at(index); }
Json& Json::At(size_t index) { return AsArray().at(index); }

size_t Json::Size() const {
  if (IsArray()) return AsArray().size();
  if (IsObject()) return AsObject().size();
  return 0;
}

void Json::PushBack(const Json& value) {
  AsArray().push_back(value);
}

std::string Json::Dump() const {
  if (IsNull()) return "null";
  if (IsBool()) return AsBool() ? "true" : "false";
  if (IsNumber()) return NumberToString(AsNumber());
  if (IsString()) return "\"" + EscapeString(AsString()) + "\"";

  if (IsArray()) {
    std::string out = "[";
    bool first = true;
    for (const auto& item : AsArray()) {
      if (!first) out += ',';
      first = false;
      out += item.Dump();
    }
    out += ']';
    return out;
  }

  std::string out = "{";
  bool first = true;
  for (const auto& kv : AsObject()) {
    if (!first) out += ',';
    first = false;
    out += "\"" + EscapeString(kv.first) + "\":" + kv.second.Dump();
  }
  out += '}';
  return out;
}

}  // namespace tr
