/* NAVMESH_GetMeshIdFromPoint__FPC4VEC4P4VEC3PUi -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the navigation mesh whose bounds hold a point and whose surface is
 * nearest to it. Returns the mesh index, or -1, and optionally the nearest point
 * and the triangle it lies in.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct NavMeshInfo {
    char pad_00[0xC];
    float minX;                 /* 0x0C */
    float minZ;                 /* 0x10 */
    float maxX;                 /* 0x14 */
    float maxZ;                 /* 0x18 */
} NavMeshInfo;

typedef struct NavMesh {
    NavMeshInfo *info;          /* 0x00 */
    void *unk_04;
    void *unk_08;
    void *unk_0C;
    void *unk_10;
} NavMesh;

extern NavMesh *D_L01_0031C588;
extern unsigned int D_L01_0031C58C;
extern int func_L01_041898(NavMesh *mesh, VEC4 *point, unsigned int triangle, unsigned char *moved);

static __inline__ int IsInBounds(const NavMesh *mesh, const VEC4 *point)
{
    int inside = 0;

    if (point->x >= mesh->info->minX && point->x <= mesh->info->maxX && point->z >= mesh->info->minZ
        && point->z <= mesh->info->maxZ) {
        inside = 1;
    }
    return inside;
}

static __inline__ NavMesh *GetMesh(int index)
{
    return &D_L01_0031C588[index];
}

int NAVMESH_GetMeshIdFromPoint__FPC4VEC4P4VEC3PUi(const VEC4 *point, VEC3 *nearest,
                                                  unsigned int *triangle)
{
    VEC3 best = { 0.0f, 0.0f, 0.0f };
    unsigned int bestTriangle = 0xFF;
    float bestDistance = 1.0e30f;
    unsigned int bestMesh = D_L01_0031C58C;
    unsigned int i;
    unsigned char inside;

    for (i = 0; i < D_L01_0031C58C; i++) {
        inside = IsInBounds(&D_L01_0031C588[i], point);
        if (inside) {
            VEC4 position;
            unsigned int found;
            float dx, dz, distance;

            position.x = point->x;
            position.y = point->y;
            position.z = point->z;
            found = func_L01_041898(GetMesh(i), &position, 0xFF, 0);
            dx = point->x - position.x;
            dz = point->z - position.z;
            distance = dx * dx + dz * dz;
            if (distance < bestDistance) {
                bestDistance = distance;
                best.x = position.x;
                best.y = position.y;
                best.z = position.z;
                bestTriangle = found;
                bestMesh = i;
            }
        }
    }
    if (bestMesh == D_L01_0031C58C) {
        return -1;
    }
    if (nearest != 0) {
        nearest->x = best.x;
        nearest->y = best.y;
        nearest->z = best.z;
    }
    if (triangle != 0) {
        *triangle = bestTriangle;
    }
    return bestMesh;
}
