#include "shader.h"
#include <include/glad/glad.h>
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>

static std::string readFile(const char* path){
  std::ifstream f(path, std::ios::binary);
  std::ostringstream ss; ss << f.rdbuf();
  return ss.str();
}

bool Shader::loadFromFiles(const char* vsPath, const char* fsPath, std::string* err){
  std::string vsSrc = readFile(vsPath);
  std::string fsSrc = readFile(fsPath);
  const char* v = vsSrc.c_str();
  const char* f = fsSrc.c_str();

  unsigned vs = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vs, 1, &v, nullptr); glCompileShader(vs);
  int ok=0; glGetShaderiv(vs, GL_COMPILE_STATUS, &ok);
  if(!ok){
    if(err){
      char log[2048]; glGetShaderInfoLog(vs, 2048, nullptr, log);
      *err = std::string("VS compile error: ")+log;
    }
    glDeleteShader(vs); return false;
  }

  unsigned fs = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fs, 1, &f, nullptr); glCompileShader(fs);
  glGetShaderiv(fs, GL_COMPILE_STATUS, &ok);
  if(!ok){
    if(err){
      char log[2048]; glGetShaderInfoLog(fs, 2048, nullptr, log);
      *err = std::string("FS compile error: ")+log;
    }
    glDeleteShader(vs); glDeleteShader(fs); return false;
  }

  id = glCreateProgram();
  glAttachShader(id, vs); glAttachShader(id, fs); glLinkProgram(id);
  glGetProgramiv(id, GL_LINK_STATUS, &ok);
  glDeleteShader(vs); glDeleteShader(fs);
  if(!ok){
    if(err){
      char log[2048]; glGetProgramInfoLog(id, 2048, nullptr, log);
      *err = std::string("Link error: ")+log;
    }
    glDeleteProgram(id); id=0; return false;
  }
  return true;
}

void Shader::use() const { glUseProgram(id); }

void Shader::setMat4(const char* name, const glm::mat4& m) const{
  int loc = glGetUniformLocation(id, name);
  glUniformMatrix4fv(loc, 1, GL_FALSE, glm::value_ptr(m));
}

void Shader::setInt(const char* name, int v) const{
  int loc = glGetUniformLocation(id, name);
  glUniform1i(loc, v);
}