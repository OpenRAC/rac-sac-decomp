/* NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4 -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the mesh and triangle on which an actor starts. A position outside every
 * mesh is moved onto the mesh whose bounds are nearest to it.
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

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct NavMeshUserData {
    unsigned char mesh;         /* 0x00 */
    unsigned char triangle;     /* 0x01 */
    unsigned char target;       /* 0x02 */
} NavMeshUserData;

extern NavMesh *D_L01_0031C588;
extern unsigned int D_L01_0031C58C;
extern int NAVMESH_GetMeshIdFromPoint__FPC4VEC4P4VEC3PUi(const VEC4 *point, VEC3 *nearest,
                                                         unsigned int *triangle);
extern int func_L01_041898(NavMesh *mesh, VEC4 *point, unsigned int triangle, unsigned char *moved);

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low) {
        return low;
    }
    if (*high < *value) {
        return high;
    }
    return value;
}

static __inline__ void ClampToBounds(VEC2 *out, const NavMeshInfo *info, const VEC4 *point)
{
    out->x = *Clamp(&point->x, &info->minX, &info->maxX);
    out->y = *Clamp(&point->z, &info->minZ, &info->maxZ);
}

static __inline__ float DistanceSquared(const VEC2 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->y - b->z;

    return dx * dx + dz * dz;
}

static __inline__ float DistanceToBounds(const NavMeshInfo *info, const VEC4 *point)
{
    VEC2 clamped;

    ClampToBounds(&clamped, info, point);
    return DistanceSquared(&clamped, point);
}

void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *user, VEC4 *position)
{
    VEC3 nearest;
    unsigned int triangle;
    int mesh;

    user->target = 0xFF;
    triangle = 0xFF;
    mesh = NAVMESH_GetMeshIdFromPoint__FPC4VEC4P4VEC3PUi(position, &nearest, &triangle);
    if (mesh != -1) {
        user->triangle = triangle;
        position->x = nearest.x;
        position->y = nearest.y;
        position->z = nearest.z;
    } else {
        float best;
        unsigned int i;

        mesh = 0;
        best = DistanceToBounds(D_L01_0031C588[0].info, position);
        for (i = 1; i < D_L01_0031C58C; i++) {
            float distance = DistanceToBounds(D_L01_0031C588[i].info, position);

            if (distance < best) {
                best = distance;
                mesh = i;
            }
        }
        user->triangle = func_L01_041898(&D_L01_0031C588[mesh], position, 0xFF, 0);
    }
    user->mesh = mesh;
}
