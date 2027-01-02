/* CrateHealth_TypeUpdateBegin__FP8MobyType -- 356 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the health crate troupe, then every live crate near the camera; a crate
 * out of range gives up its powerup.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct Moby;

typedef struct CrateHealthParams {
    char pad_00[0x10];
    struct Moby *powerup;           /* 0x10 */
} CrateHealthParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x14];
    CrateHealthParams *params;      /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

typedef struct MATRIX4 {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct CrateShared_Troupe {
    char pad_00[0x50];
    unsigned char idsAssigned;      /* 0x50 */
} CrateShared_Troupe;

extern CrateShared_Troupe g_crateHealth;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern float D_L01_002AB720;

extern void CrateShared_ReassignAPE_GeomInstIDs__FP18CrateShared_Troupe(CrateShared_Troupe *troupe);
extern void CrateShared_TroupeUpdate__FP18CrateShared_Troupe(CrateShared_Troupe *troupe);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void CrateHealth_Update__FP4Mobyf(Moby *moby, float dt);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ float DistanceSquared(const VEC4 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

void CrateHealth_TypeUpdateBegin__FP8MobyType(MobyType *type)
{
    const MATRIX4 *camera;

    if (!g_crateHealth.idsAssigned) {
        g_crateHealth.idsAssigned = 1;
        CrateShared_ReassignAPE_GeomInstIDs__FP18CrateShared_Troupe(&g_crateHealth);
    }
    CrateShared_TroupeUpdate__FP18CrateShared_Troupe(&g_crateHealth);

    camera = GetCameraMatrix();
    if (camera != 0) {
        float limit = D_L01_002AB720 * D_L01_002AB720;
        const VEC4 *cameraPos = &camera->pos;
        Moby *moby = type->mobys;
        Moby *end = moby + type->numMobys;

        for (; moby != end; moby++) {
            if ((moby->flags & 7) == 1) {
                if (DistanceSquared(&moby->pos, cameraPos) > limit) {
                    CrateHealthParams *params = moby->params;

                    if (params->powerup != 0) {
                        MOBY_DestroyMoby__FP4MobybN21(params->powerup, 0, 1, 1);
                        params->powerup = 0;
                    }
                } else {
                    CrateHealth_Update__FP4Mobyf(moby, 1.0f / 25.0f);
                }
            }
        }
    }
}
