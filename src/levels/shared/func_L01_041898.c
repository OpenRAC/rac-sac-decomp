/* func_L01_041898 -- 764 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the triangle of a walkable mesh under a point, trying a known triangle
 * first. A point outside the mesh is moved to the nearest corner or edge; the
 * index of the triangle is returned and moved tells whether that happened. As in
 * the retail code, moved is cleared first and then, after the same test, set to 1.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MeshEdge {
    float normalX;                  /* 0x00 */
    float normalZ;                  /* 0x04 */
    float distance;                 /* 0x08 */
} MeshEdge;

typedef struct MeshTriangle {
    unsigned short corner[3];       /* 0x00 */
    unsigned short pad_06;
    MeshEdge edge[3];               /* 0x08 */
    int field_2C;                   /* 0x2C */
} MeshTriangle;

typedef struct MeshHeader {
    int field_00;                   /* 0x00 */
    int triangleCount;              /* 0x04 */
} MeshHeader;

typedef struct Mesh {
    MeshHeader *header;             /* 0x00 */
    VEC3 *vertices;                 /* 0x04 */
    MeshTriangle *triangles;        /* 0x08 */
} Mesh;

extern int func_L01_041570(Mesh *mesh, VEC3 *point, int triangle);
extern void func_L01_0425D8(VEC3 *point, Mesh *mesh, MeshTriangle *triangle);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

int func_L01_041898(Mesh *mesh, VEC3 *point, int hint, unsigned char *moved)
{
    MeshTriangle *triangle;
    MeshTriangle *end;
    MeshTriangle *nearest;
    VEC3 *nearestCorner;
    float nearestDistance;
    float x;
    float z;

    if (hint != 0xFF) {
        int found = func_L01_041570(mesh, point, hint);

        if (found != 0xFF) {
            if (moved != 0)
                *moved = 0;
            return found;
        }
    }
    x = point->x;
    z = point->z;
    nearest = 0;
    nearestCorner = 0;
    nearestDistance = 100000000.0f;
    triangle = mesh->triangles;
    end = triangle + mesh->header->triangleCount;
    for (; triangle != end; triangle++) {
        unsigned int i;
        int inside;

        for (i = 0, inside = 1; i < 3; i++) {
            float distance = x * triangle->edge[i].normalX + z * triangle->edge[i].normalZ + triangle->edge[i].distance;

            if (distance > 0.01f) {
                VEC3 *from = &mesh->vertices[triangle->corner[i]];
                VEC3 *to = &mesh->vertices[triangle->corner[(i + 1) % 3]];
                VEC2 side;
                VEC2 offset;
                float along;

                inside = 0;
                side.x = to->x - from->x;
                side.y = to->z - from->z;
                offset.x = x - from->x;
                offset.y = z - from->z;
                along = offset.x * side.x + offset.y * side.y;
                if (along <= 0.0f) {
                    float square = DistanceSquared(point, from);
                    if (square < nearestDistance) {
                        nearestCorner = from;
                        nearestDistance = square;
                        nearest = triangle;
                    }
                } else if (along >= side.x * side.x + side.y * side.y) {
                    float square = DistanceSquared(point, to);
                    if (square < nearestDistance) {
                        nearestCorner = to;
                        nearestDistance = square;
                        nearest = triangle;
                    }
                } else {
                    float square = distance * distance;
                    if (square < nearestDistance) {
                        nearestDistance = square;
                        nearestCorner = 0;
                        nearest = triangle;
                    }
                }
                break;
            }
        }
        if (inside)
            break;
    }
    if (moved != 0)
        *moved = 0;
    if (triangle == end) {
        if (nearestCorner != 0) {
            point->x = nearestCorner->x;
            point->z = nearestCorner->z;
        } else {
            func_L01_0425D8(point, mesh, nearest);
        }
        if (moved != 0)
            *moved = 1;
        return nearest - mesh->triangles;
    }
    return triangle - mesh->triangles;
}
