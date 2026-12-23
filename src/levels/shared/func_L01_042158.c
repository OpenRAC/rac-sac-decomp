/* func_L01_042158 -- 1088 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the triangle of a walk mesh that holds a position, starting from a known
 * triangle: that one first, then its neighbours, then all others. 0xFF if none.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

/* One side of a triangle seen from above; positive values lie outside. */
typedef struct Edge {
    float a, b, c;
} Edge;

typedef struct Triangle {
    char pad_00[8];
    Edge edges[3];                          /* 0x08 */
    char pad_2C[4];
} Triangle;

/* The triangles on the other side of the three edges, 0xFF for none. */
typedef struct Neighbours {
    unsigned char index[3];
} Neighbours;

typedef struct MeshHeader {
    char pad_00[4];
    int numTriangles;                       /* 0x04 */
} MeshHeader;

typedef struct WalkMesh {
    MeshHeader *header;                     /* 0x00 */
    char pad_04[4];
    Triangle *triangles;                    /* 0x08 */
    Neighbours *neighbours;                 /* 0x0C */
    char pad_10[4];
} WalkMesh;

extern WalkMesh *D_L01_0031C588;

static __inline__ unsigned char IsInside(const Triangle *tri, const VEC3 *pos)
{
    float x = pos->x;
    float z = pos->z;

    if (x * tri->edges[0].a + z * tri->edges[0].b + tri->edges[0].c > 0.01f
        || x * tri->edges[1].a + z * tri->edges[1].b + tri->edges[1].c > 0.01f
        || x * tri->edges[2].a + z * tri->edges[2].b + tri->edges[2].c > 0.01f) {
        return 0;
    }
    return 1;
}

/* The neighbours of triangle i. */
static __inline__ Neighbours *At(Neighbours *list, int i)
{
    return &list[i];
}

int func_L01_042158(const VEC3 *pos, int meshIndex, int start)
{
    WalkMesh *mesh = &D_L01_0031C588[meshIndex];
    Triangle *current = &mesh->triangles[start];
    Triangle *side0 = 0;
    Triangle *side1 = 0;
    Triangle *side2 = 0;
    Triangle *tri;
    Triangle *end;
    Neighbours *neighbours;
    int index;

    if (IsInside(current, pos)) {
        return start;
    }
    neighbours = At(mesh->neighbours, start);
    index = neighbours->index[0];
    if (index != 0xFF) {
        side0 = &mesh->triangles[index];
        if (IsInside(side0, pos)) {
            return index;
        }
    }
    index = neighbours->index[1];
    if (index != 0xFF) {
        side1 = &mesh->triangles[index];
        if (IsInside(side1, pos)) {
            return index;
        }
    }
    index = neighbours->index[2];
    if (index != 0xFF) {
        side2 = &mesh->triangles[index];
        if (IsInside(side2, pos)) {
            return index;
        }
    }
    end = &mesh->triangles[mesh->header->numTriangles];
    for (tri = mesh->triangles; tri != end; tri++) {
        if (tri != current && tri != side0 && tri != side1 && tri != side2) {
            if (IsInside(tri, pos)) {
                return tri - mesh->triangles;
            }
        }
    }
    return 0xFF;
}
