#pragma once
#include <unordered_map>
#include <glm/glm.hpp>
#include "chunk.h"

struct FastNoiseLite; // fwd from external header-only

struct World {
  // Hash for ChunkPos
  struct KeyHash {
    size_t operator()(const ChunkPos& p) const noexcept {
      // mix 3 ints into size_t
      uint64_t x=p.x*73856093u, y=p.y*19349663u, z=p.z*83492791u;
      return (size_t)(x ^ y ^ z);
    }
  };
  struct KeyEq { bool operator()(const ChunkPos&a, const ChunkPos&b) const noexcept { return a.x==b.x && a.y==b.y && a.z==b.z; } };

  std::unordered_map<ChunkPos, Chunk, KeyHash, KeyEq> chunks;

  // Noise
  FastNoiseLite* noise = nullptr; // owned elsewhere or created in ctor

  World();
  ~World();

  Chunk* getOrCreate(const ChunkPos& cpos);
  BlockId getBlock(int wx,int wy,int wz) const; // world-space block lookup (0 if missing)

  void generateChunk(Chunk& c); // fill voxels by heightmap
  void meshChunk(Chunk& c);     // build/upload mesh if dirty
};