#pragma once
#include <string>
#include <glm/glm.hpp>

class Shader {
public:
  unsigned id = 0;
  bool loadFromFiles(const char* vsPath, const char* fsPath, std::string* err=nullptr);
  void use() const;
  void setMat4(const char* name, const glm::mat4& m) const;
  void setInt(const char* name, int v) const;
};