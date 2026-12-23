/* func_L01_0414B0 -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the ground positions of the two ends of a triangle edge and, if
 * asked for, the direction along it.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct EdgePlane {
    float z; /* 0x0 */
    float x; /* 0x4 */
    float d; /* 0x8 */
} EdgePlane;

typedef struct MeshTriangle {
    unsigned short vertex[3]; /* 0x00 */
    unsigned short unk_06;
    EdgePlane edges[3];       /* 0x08 */
} MeshTriangle;

typedef struct Mesh {
    int unk_00;
    VEC3 *vertices; /* 0x04 */
} Mesh;

static __inline__ void GetGroundPoint(VEC2 *out, const VEC3 *vertex)
{
    out->x = vertex->x;
    out->y = vertex->z;
}

void func_L01_0414B0(VEC2 *start, VEC2 *end, VEC2 *direction, const Mesh *mesh, const MeshTriangle *triangle,
                     int edge)
{
    int first = edge - 1;

    GetGroundPoint(start, &mesh->vertices[triangle->vertex[first]]);
    GetGroundPoint(end, &mesh->vertices[triangle->vertex[first == 2 ? 0 : edge]]);
    if (direction != 0) {
        const EdgePlane *plane = &triangle->edges[first];

        direction->x = plane->x;
        direction->y = -plane->z;
    }
}
