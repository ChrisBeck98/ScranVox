#pragma once
#include <vector>
#include <glm/glm.hpp>

struct Vertex { glm::vec3 p; glm::vec3 n; glm::vec2 uv; };

struct Mesh {
  std::vector<Vertex> v;
  std::vector<unsigned> i;
};

struct GpuMesh {
  unsigned vao=0, vbo=0, ebo=0;
  unsigned indexCount=0;
  bool valid() const { return vao!=0; }
};

unsigned createProceduralAtlas(int tilesX=4, int tilesY=4, int tilePx=64);
void uploadMesh(const Mesh& m, GpuMesh& out);
void drawMesh(const GpuMesh& m);
unsigned loadTexture2D(const char* path); 
