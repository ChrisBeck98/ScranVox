#pragma once
#include <array>
#include <functional>
#include <glm/glm.hpp>
#include "../gfx/renderer.h"
#include "block.h"

struct Chunk;

// Neighbor accessor: world-space block lookup relative to chunk edges
using NeighborFn = std::function<BlockId(int wx, int wy, int wz)>;

Mesh buildChunkMeshFaceCulled(const Chunk* c, const NeighborFn& getNeighborBlock);

// UV computation helpers
inline std::array<glm::vec2,4> uvFromTile(TileUV t, int tilesX=4, int tilesY=4){
  const float sx = 1.0f / float(tilesX);
  const float sy = 1.0f / float(tilesY);
  const float u0 = t.tx * sx;
  const float v0 = t.ty * sy;
  const float u1 = u0 + sx;
  const float v1 = v0 + sy;
  return { glm::vec2(u0,v0), glm::vec2(u1,v0), glm::vec2(u1,v1), glm::vec2(u0,v1) };
}