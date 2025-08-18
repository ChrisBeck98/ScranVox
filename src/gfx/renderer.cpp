#include "renderer.h"
#include <include/glad/glad.h>
#include <vector>
#define STB_IMAGE_IMPLEMENTATION
#include "../stb_image.h"

unsigned createProceduralAtlas(int tilesX, int tilesY, int tilePx){
  const int W = tilesX*tilePx;
  const int H = tilesY*tilePx;
  std::vector<unsigned char> img(W*H*3);

  // Fill each tile with a different flat color, with a subtle checker for detail
  for(int ty=0; ty<tilesY; ++ty){
    for(int tx=0; tx<tilesX; ++tx){
      int r = (37 * (tx+1) + 73 * (ty+1)) % 256;
      int g = (97 * (tx+2) + 53 * (ty+3)) % 256;
      int b = (19 * (tx+3) + 113* (ty+5)) % 256;
      for(int y=0; y<tilePx; ++y){
        for(int x=0; x<tilePx; ++x){
          bool chk = ((x/8 + y/8) & 1) == 0;
          int ix = (ty*tilePx + y)*W + (tx*tilePx + x);
          img[ix*3+0] = (unsigned char)((chk? r: (r*3)/4));
          img[ix*3+1] = (unsigned char)((chk? g: (g*3)/4));
          img[ix*3+2] = (unsigned char)((chk? b: (b*3)/4));
        }
      }
    }
  }

  unsigned tex=0; glGenTextures(1, &tex);
  glBindTexture(GL_TEXTURE_2D, tex);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, W, H, 0, GL_RGB, GL_UNSIGNED_BYTE, img.data());
  glGenerateMipmap(GL_TEXTURE_2D);
  return tex;
}

void uploadMesh(const Mesh& m, GpuMesh& out){
  if(out.vao==0){
    glGenVertexArrays(1, &out.vao);
    glGenBuffers(1, &out.vbo);
    glGenBuffers(1, &out.ebo);
  }
  glBindVertexArray(out.vao);
  glBindBuffer(GL_ARRAY_BUFFER, out.vbo);
  glBufferData(GL_ARRAY_BUFFER, m.v.size()*sizeof(Vertex), m.v.data(), GL_STATIC_DRAW);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, out.ebo);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, m.i.size()*sizeof(unsigned), m.i.data(), GL_STATIC_DRAW);

  glEnableVertexAttribArray(0); // pos
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex,p));
  glEnableVertexAttribArray(1); // normal
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex,n));
  glEnableVertexAttribArray(2); // uv
  glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex,uv));

  out.indexCount = (unsigned)m.i.size();
  glBindVertexArray(0);
}

void drawMesh(const GpuMesh& m){
  if(!m.valid() || m.indexCount==0) return;
  glBindVertexArray(m.vao);
  glDrawElements(GL_TRIANGLES, (GLsizei)m.indexCount, GL_UNSIGNED_INT, 0);
  glBindVertexArray(0);
}

unsigned loadTexture2D(const char* path) {
    int w, h, n;
    stbi_uc* data = stbi_load(path, &w, &h, &n, 4);
    if (!data) return 0;

    unsigned tex = 0; glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    stbi_image_free(data);
    return tex;
}
