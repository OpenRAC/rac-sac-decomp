/* func_L01_041570 -- 804 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the triangle of a navigation mesh that holds a point, looking at the
 * given triangle first and then at its three neighbours. Returns 255 if none
 * of them does.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct NavEdge {
    float a, b, c;
} NavEdge;

typedef struct NavTriangle {
    char pad_00[8];
    NavEdge edge[3]; /* 0x08 */
    char pad_2C[4];
} NavTriangle;

typedef struct NavMesh {
    char pad_00[8];
    NavTriangle *triangles;    /* 0x08 */
    unsigned char *neighbours; /* 0x0C, three per triangle */
} NavMesh;

static __inline__ unsigned char IsInTriangle(const NavMesh *mesh, const VEC3 *point, unsigned int index)
{
    const NavTriangle *tri = &mesh->triangles[index];
    float x = point->x;
    float z = point->z;

    if (x * tri->edge[0].a + z * tri->edge[0].b + tri->edge[0].c > 0.01f) {
        return 0;
    }
    if (x * tri->edge[1].a + z * tri->edge[1].b + tri->edge[1].c > 0.01f) {
        return 0;
    }
    if (x * tri->edge[2].a + z * tri->edge[2].b + tri->edge[2].c > 0.01f) {
        return 0;
    }
    return 1;
}

static __inline__ const unsigned char *Neighbours(const NavMesh *mesh)
{
    return mesh->neighbours;
}

unsigned int func_L01_041570(const NavMesh *mesh, const VEC3 *point, unsigned int index)
{
    const unsigned char *neighbours;
    unsigned int next;

    if (IsInTriangle(mesh, point, index)) {
        return index;
    }
    neighbours = Neighbours(mesh) + index * 3;
    next = neighbours[0];
    if (next != 255 && IsInTriangle(mesh, point, next)) {
        return next;
    }
    next = neighbours[1];
    if (next != 255 && IsInTriangle(mesh, point, next)) {
        return next;
    }
    next = neighbours[2];
    if (next != 255 && IsInTriangle(mesh, point, next)) {
        return next;
    }
    return 255;
}
