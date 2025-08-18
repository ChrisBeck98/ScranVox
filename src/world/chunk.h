#pragma once
#include <array>
#include <cstddef>
#include <glm/glm.hpp>
#include "block.h"
#include "../gfx/renderer.h"

struct ChunkPos { int x=0,y=0,z=0; };

struct Chunk {
  ChunkPos pos{}; // chunk grid coords
  std::array<BlockId, CHUNK_SIZE*CHUNK_SIZE*CHUNK_SIZE> voxels{};
  bool dirty = true;

  GpuMesh gpu;
  size_t index_count = 0; // for stats

  inline BlockId get(int x,int y,int z) const {
    return voxels[(y*CHUNK_SIZE + z)*CHUNK_SIZE + x];
  }
  inline void set(int x,int y,int z, BlockId id){
    voxels[(y*CHUNK_SIZE + z)*CHUNK_SIZE + x] = id; dirty=true;
  }

  glm::vec3 worldMin() const {
    return glm::vec3(pos.x*CHUNK_SIZE, pos.y*CHUNK_SIZE, pos.z*CHUNK_SIZE);
  }
  glm::vec3 worldMax() const {
    return worldMin() + glm::vec3(CHUNK_SIZE);
  }
};