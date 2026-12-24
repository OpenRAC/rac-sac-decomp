/* EnemyController_EnvCollision__FP21EnemyCtrlr_UpdateDataUiPUcUc -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes eight enemies per call out of the world mesh, going round the list
 * from the given index, and stores the index where the next call goes on.
 * The game stores the copied height of the sphere centre, and later that of
 * the enemy, and then overwrites each with the height corrected by the radius.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16DFD8.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct CollisionMesh CollisionMesh;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
} Moby;

typedef struct EnemyInfo {
    Moby *moby; /* 0x00 */
    char pad_04[0xC];
    float radius; /* 0x10 */
} EnemyInfo;

typedef struct EnemyCtrlr_UpdateData {
    EnemyInfo *info; /* 0x00 */
    char pad_04[0x18];
    unsigned char next; /* 0x1C */
    char pad_1D[3];
} EnemyCtrlr_UpdateData;

extern CollisionMesh *G_pPrimaryCollisionMesh;

extern int COL_CollideSphereWithWorldMesh__FP4VEC3fPC13CollisionMesh(VEC3 *center, float radius,
                                                                    const CollisionMesh *mesh);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void EnemyController_EnvCollision__FP21EnemyCtrlr_UpdateDataUiPUcUc(EnemyCtrlr_UpdateData *data, unsigned int count,
                                                                    unsigned char *next, unsigned char start)
{
    VEC3 center;
    EnemyInfo *info;
    Moby *moby;
    VEC3 *pos;
    float radius;
    unsigned char index;
    unsigned int i;

    index = start;
    index = index % count;
    i = 0;
    do {
        info = data[index].info;
        moby = info->moby;
        radius = info->radius;
        pos = &moby->pos;
        CopyVec3(&center, pos);
        center.y += radius;
        if (COL_CollideSphereWithWorldMesh__FP4VEC3fPC13CollisionMesh(&center, radius, G_pPrimaryCollisionMesh) != 0) {
            CopyVec3(pos, &center);
            pos->y -= radius;
            MOBY_Moved__FP4Moby(moby);
        }
        index = (index + 1) % count;
        i++;
    } while (i < 8);
    *next = data[index].next;
}
