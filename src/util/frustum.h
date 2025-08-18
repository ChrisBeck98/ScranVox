#pragma once
#include <glm/glm.hpp>

struct Frustum {
  // 6 planes: x+, x-, y+, y-, z+, z-
  glm::vec4 p[6]; // plane in form (a,b,c,d) with ax+by+cz+d = 0
};

inline Frustum extractFrustum(const glm::mat4& VP){
  Frustum f{};
  // Left
  f.p[0] = glm::vec4(
    VP[0][3] + VP[0][0],
    VP[1][3] + VP[1][0],
    VP[2][3] + VP[2][0],
    VP[3][3] + VP[3][0]);
  // Right
  f.p[1] = glm::vec4(
    VP[0][3] - VP[0][0],
    VP[1][3] - VP[1][0],
    VP[2][3] - VP[2][0],
    VP[3][3] - VP[3][0]);
  // Bottom
  f.p[2] = glm::vec4(
    VP[0][3] + VP[0][1],
    VP[1][3] + VP[1][1],
    VP[2][3] + VP[2][1],
    VP[3][3] + VP[3][1]);
  // Top
  f.p[3] = glm::vec4(
    VP[0][3] - VP[0][1],
    VP[1][3] - VP[1][1],
    VP[2][3] - VP[2][1],
    VP[3][3] - VP[3][1]);
  // Near
  f.p[4] = glm::vec4(
    VP[0][3] + VP[0][2],
    VP[1][3] + VP[1][2],
    VP[2][3] + VP[2][2],
    VP[3][3] + VP[3][2]);
  // Far
  f.p[5] = glm::vec4(
    VP[0][3] - VP[0][2],
    VP[1][3] - VP[1][2],
    VP[2][3] - VP[2][2],
    VP[3][3] - VP[3][2]);

  // normalize planes
  for (int i=0;i<6;++i){
    glm::vec3 n = glm::vec3(f.p[i]);
    float l = glm::length(n);
    if(l>0.0f) f.p[i] /= l;
  }
  return f;
}

inline bool aabbInFrustum(const Frustum& f, const glm::vec3& mn, const glm::vec3& mx){
  for(int i=0;i<6;++i){
    const glm::vec3 n = glm::vec3(f.p[i]);
    const float d = f.p[i].w;
    // positive vertex wrt plane normal
    glm::vec3 p = glm::vec3(
      (n.x >= 0 ? mx.x : mn.x),
      (n.y >= 0 ? mx.y : mn.y),
      (n.z >= 0 ? mx.z : mn.z));
    if (glm::dot(n, p) + d < 0.0f) return false;
  }
  return true;
}