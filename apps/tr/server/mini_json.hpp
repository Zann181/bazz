#pragma once

#include <map>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

namespace tr {

class Json {
 public:
  using Object = std::map<std::string, Json>;
  using Array = std::vector<Json>;

  Json();
  explicit Json(std::nullptr_t);
  explicit Json(bool v);
  explicit Json(double v);
  explicit Json(int v);
  explicit Json(const std::string& v);
  explicit Json(std::string&& v);
  explicit Json(const char* v);
  explicit Json(const Object& v);
  explicit Json(Object&& v);
  explicit Json(const Array& v);
  explicit Json(Array&& v);

  static Json Parse(const std::string& text);

  static Json MakeObject();
  static Json MakeArray();

  bool IsNull() const;
  bool IsBool() const;
  bool IsNumber() const;
  bool IsString() const;
  bool IsObject() const;
  bool IsArray() const;

  bool AsBool() const;
  double AsNumber() const;
  const std::string& AsString() const;
  const Object& AsObject() const;
  const Array& AsArray() const;

  Object& AsObject();
  Array& AsArray();

  const Json& At(const std::string& key) const;
  Json& At(const std::string& key);
  bool Has(const std::string& key) const;

  const Json& At(size_t index) const;
  Json& At(size_t index);
  size_t Size() const;

  void PushBack(const Json& value);

  std::string Dump() const;

 private:
  using Value = std::variant<std::nullptr_t, bool, double, std::string, Object, Array>;
  Value value_;
};

}  // namespace tr
