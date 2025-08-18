#include "mesher.h"
#include "chunk.h"

static inline bool isInside(int x, int y, int z) {
    return x >= 0 && x < CHUNK_SIZE && y >= 0 && y < CHUNK_SIZE && z >= 0 && z < CHUNK_SIZE;
}

// All quads specified CCW when viewed from OUTSIDE the block.
Mesh buildChunkMeshFaceCulled(const Chunk* c, const NeighborFn& getNeighbor) {
    Mesh m; m.v.reserve(20000); m.i.reserve(30000);

    auto addQuad = [&](const glm::vec3& p0, const glm::vec3& p1, const glm::vec3& p2, const glm::vec3& p3,
        const glm::vec3& n, const std::array<glm::vec2, 4>& uv) {
            unsigned base = (unsigned)m.v.size();
            m.v.push_back({ p0,n,uv[0] }); // 0
            m.v.push_back({ p1,n,uv[1] }); // 1
            m.v.push_back({ p2,n,uv[2] }); // 2
            m.v.push_back({ p3,n,uv[3] }); // 3
            m.i.insert(m.i.end(), { base, base + 1, base + 2, base, base + 2, base + 3 });
        };

    const glm::vec3 chunkBase = glm::vec3(c->pos.x * CHUNK_SIZE, c->pos.y * CHUNK_SIZE, c->pos.z * CHUNK_SIZE);

    for (int y = 0; y < CHUNK_SIZE; ++y)
        for (int z = 0; z < CHUNK_SIZE; ++z)
            for (int x = 0; x < CHUNK_SIZE; ++x) {
                BlockId id = c->get(x, y, z);
                if (!id) continue;

                const glm::vec3 b = chunkBase + glm::vec3(x, y, z);

                // +X
                if ((isInside(x + 1, y, z) ? c->get(x + 1, y, z) == 0 : getNeighbor((int)b.x + 1, (int)b.y, (int)b.z) == 0)) {
                    auto uv = uvFromTile(tileFor(id, Face::PX));
                    addQuad(
                        b + glm::vec3(1, 0, 0),
                        b + glm::vec3(1, 1, 0),
                        b + glm::vec3(1, 1, 1),
                        b + glm::vec3(1, 0, 1),
                        glm::vec3(1, 0, 0), uv);
                }

                // -X
                if ((isInside(x - 1, y, z) ? c->get(x - 1, y, z) == 0 : getNeighbor((int)b.x - 1, (int)b.y, (int)b.z) == 0)) {
                    auto uv = uvFromTile(tileFor(id, Face::NX));
                    addQuad(
                        b + glm::vec3(0, 0, 0),
                        b + glm::vec3(0, 0, 1),
                        b + glm::vec3(0, 1, 1),
                        b + glm::vec3(0, 1, 0),
                        glm::vec3(-1, 0, 0), uv);
                }

                // +Y (top)
                if ((isInside(x, y + 1, z) ? c->get(x, y + 1, z) == 0 : getNeighbor((int)b.x, (int)b.y + 1, (int)b.z) == 0)) {
                    auto uv = uvFromTile(tileFor(id, Face::PY));
                    addQuad(
                        b + glm::vec3(0, 1, 0),
                        b + glm::vec3(0, 1, 1),
                        b + glm::vec3(1, 1, 1),
                        b + glm::vec3(1, 1, 0),
                        glm::vec3(0, 1, 0), uv);
                }

                // -Y (bottom)
                if ((isInside(x, y - 1, z) ? c->get(x, y - 1, z) == 0 : getNeighbor((int)b.x, (int)b.y - 1, (int)b.z) == 0)) {
                    auto uv = uvFromTile(tileFor(id, Face::NY));
                    addQuad(
                        b + glm::vec3(0, 0, 0),
                        b + glm::vec3(1, 0, 0),
                        b + glm::vec3(1, 0, 1),
                        b + glm::vec3(0, 0, 1),
                        glm::vec3(0, -1, 0), uv);
                }

                // +Z
                if ((isInside(x, y, z + 1) ? c->get(x, y, z + 1) == 0 : getNeighbor((int)b.x, (int)b.y, (int)b.z + 1) == 0)) {
                    auto uv = uvFromTile(tileFor(id, Face::PZ));
                    addQuad(
                        b + glm::vec3(0, 0, 1),
                        b + glm::vec3(1, 0, 1),
                        b + glm::vec3(1, 1, 1),
                        b + glm::vec3(0, 1, 1),
                        glm::vec3(0, 0, 1), uv);
                }

                // -Z
                if ((isInside(x, y, z - 1) ? c->get(x, y, z - 1) == 0 : getNeighbor((int)b.x, (int)b.y, (int)b.z - 1) == 0)) {
                    auto uv = uvFromTile(tileFor(id, Face::NZ));
                    addQuad(
                        b + glm::vec3(0, 0, 0),
                        b + glm::vec3(0, 1, 0),
                        b + glm::vec3(1, 1, 0),
                        b + glm::vec3(1, 0, 0),
                        glm::vec3(0, 0, -1), uv);
                }
            }
    return m;
}
