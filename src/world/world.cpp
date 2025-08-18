#include "world.h"
#include <FastNoiseLite.h>
#include "mesher.h"

World::World(){
  noise = new FastNoiseLite();
  noise->SetNoiseType(FastNoiseLite::NoiseType_Perlin);
  noise->SetFrequency(0.02f);
}

World::~World(){ delete noise; }

Chunk* World::getOrCreate(const ChunkPos& cpos){
  auto it = chunks.find(cpos);
  if(it!=chunks.end()) return &it->second;
  Chunk c; c.pos = cpos; c.dirty = true;
  auto [iter, _] = chunks.emplace(cpos, std::move(c));
  generateChunk(iter->second);
  return &iter->second;
}

BlockId World::getBlock(int wx,int wy,int wz) const{
  int cx = (wx>=0? wx / CHUNK_SIZE : (wx+1)/CHUNK_SIZE - 1);
  int cy = (wy>=0? wy / CHUNK_SIZE : (wy+1)/CHUNK_SIZE - 1);
  int cz = (wz>=0? wz / CHUNK_SIZE : (wz+1)/CHUNK_SIZE - 1);
  int lx = wx - cx*CHUNK_SIZE;
  int ly = wy - cy*CHUNK_SIZE;
  int lz = wz - cz*CHUNK_SIZE;
  ChunkPos cp{cx,cy,cz};
  auto it = chunks.find(cp);
  if(it==chunks.end()) return 0;
  if(lx<0||lx>=CHUNK_SIZE||ly<0||ly>=CHUNK_SIZE||lz<0||lz>=CHUNK_SIZE) return 0;
  return it->second.get(lx,ly,lz);
}

void World::generateChunk(Chunk& c){
  // Simple height map based on x,z; y is vertical index. Ground around y=24.
  for(int y=0;y<CHUNK_SIZE;++y)
  for(int z=0;z<CHUNK_SIZE;++z)
  for(int x=0;x<CHUNK_SIZE;++x){
    int wx = c.pos.x*CHUNK_SIZE + x;
    int wy = c.pos.y*CHUNK_SIZE + y;
    int wz = c.pos.z*CHUNK_SIZE + z;

    // Only generate for layers around y=0..3 chunks
    float h = 24.0f + 12.0f*noise->GetNoise((float)wx, (float)wz);
    BlockId id = 0;
    if (wy <= (int)h) {
      if (wy > (int)h-1) id = 1;      // grass
      else if (wy > (int)h-4) id = 2; // dirt
      else id = 3;                    // stone
    }
    c.set(x,y,z,id);
  }
  c.dirty = true;
}

void World::meshChunk(Chunk& c){
  if(!c.dirty) return;
  NeighborFn neigh = [&](int wx,int wy,int wz){ return this->getBlock(wx,wy,wz); };
  Mesh m = buildChunkMeshFaceCulled(&c, neigh);
  uploadMesh(m, c.gpu);
  c.index_count = m.i.size();
  c.dirty = false;
}