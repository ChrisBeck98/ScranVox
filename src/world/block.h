#pragma once
#include <cstdint>

using BlockId = uint16_t; // 0 = air

constexpr int CHUNK_SIZE = 16;

enum Face : uint8_t { PX=0, NX=1, PY=2, NY=3, PZ=4, NZ=5 };

struct TileUV {
  // Tile grid coordinates (integer) inside a TILES_X by TILES_Y atlas
  int tx, ty;
};

// Simple block palette
inline TileUV tileFor(BlockId id, Face /*f*/){
  // map block id to a tile (tx,ty) in a 4x4 atlas
  // 1: grass, 2: dirt, 3: stone, 4: sand
  switch(id){
    case 1: return {0,0};
    case 2: return {1,0};
    case 3: return {2,0};
    case 4: return {3,0};
    default: return {0,1};
  }
}