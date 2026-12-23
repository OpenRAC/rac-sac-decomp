/* NAVMESH_IsInTri__FPC4VEC3UcUc -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a point lies inside a triangle of a navigation mesh, seen from
 * above: it may not be in front of any of the three edge lines.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

/* Line a * x + b * z + c = 0 along one side of a triangle. */
typedef struct NavEdge {
    float a, b, c;
} NavEdge;

typedef struct NavTriangle {
    char pad_00[8];
    NavEdge edges[3];           /* 0x08 */
    char pad_2C[4];
} NavTriangle;

typedef struct NavMesh {
    void *info;                 /* 0x00 */
    void *unk_04;
    NavTriangle *triangles;     /* 0x08 */
    void *unk_0C;
    void *unk_10;
} NavMesh;

extern NavMesh *D_L01_0031C588;

static __inline__ NavMesh *GetMesh(NavMesh *meshes, int index)
{
    return &meshes[index];
}

static __inline__ NavTriangle *GetTriangle(NavMesh *mesh, int index)
{
    return &mesh->triangles[index];
}

int NAVMESH_IsInTri__FPC4VEC3UcUc(const VEC3 *point, unsigned char triangle, unsigned char mesh)
{
    NavTriangle *tri = GetTriangle(GetMesh(D_L01_0031C588, mesh), triangle);

    if (point->x * tri->edges[0].a + point->z * tri->edges[0].b + tri->edges[0].c > 0.01f) {
        return 0;
    }
    if (point->x * tri->edges[1].a + point->z * tri->edges[1].b + tri->edges[1].c > 0.01f) {
        return 0;
    }
    if (point->x * tri->edges[2].a + point->z * tri->edges[2].b + tri->edges[2].c > 0.01f) {
        return 0;
    }
    return 1;
}
