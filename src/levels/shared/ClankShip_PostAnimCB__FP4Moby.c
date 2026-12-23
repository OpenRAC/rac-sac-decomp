/* ClankShip_PostAnimCB__FP4Moby -- 672 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the world matrices of the ship's exhaust joints, turning their forward axes
 * around, and emits the exhaust particles that suit the ship's current phase.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[6];
    unsigned char phase;            /* 0x46 */
} Moby;

typedef struct RatchetShipExhaust_JointStorage {
    unsigned int bone;              /* 0x00 */
    int field_04;                   /* 0x04 */
    MATRIX4 matrix;                 /* 0x08 */
} RatchetShipExhaust_JointStorage;

extern int D_L04_00289274;                                  /* exhaust effect */
extern unsigned int D_L04_00289278;                         /* number of main joints */
extern RatchetShipExhaust_JointStorage D_L04_00289280[];    /* main joints */
extern unsigned int D_L04_00289310;                         /* number of thrust joints */
extern RatchetShipExhaust_JointStorage D_L04_00289318[];    /* thrust joints */
extern RatchetShipExhaust_JointStorage g_OldClankShipEngineThrustJoints[];

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *mtx,
                                                            unsigned int bone, int flag, int t);
extern void RatchetShipExhaust_EmitParticles__FiUiUiP31RatchetShipExhaust_JointStorageff(
    int effect, unsigned int engine, unsigned int count, RatchetShipExhaust_JointStorage *joints,
    float height, float range);

static __inline__ void SetVector(VEC4 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void ClankShip_PostAnimCB__FP4Moby(Moby *self)
{
    unsigned int i;
    int engine;

    for (i = 0; i < D_L04_00289278; i++) {
        MATRIX4 *matrix = &D_L04_00289280[i].matrix;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, matrix, D_L04_00289280[i].bone, 1, 0);
        SetVector(&matrix->row[2], -matrix->row[2].x, -matrix->row[2].y, -matrix->row[2].z);
    }

    g_OldClankShipEngineThrustJoints[0] = D_L04_00289318[0];
    for (i = 0; i < D_L04_00289310; i++) {
        MATRIX4 *matrix = &D_L04_00289318[i].matrix;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, matrix, D_L04_00289318[i].bone, 1, 0);
        SetVector(&matrix->row[2], -matrix->row[2].x, -matrix->row[2].y, -matrix->row[2].z);
    }

    switch (self->phase) {
    case 2:
    case 4:
        for (engine = 0; engine < 2; engine++)
            RatchetShipExhaust_EmitParticles__FiUiUiP31RatchetShipExhaust_JointStorageff(
                D_L04_00289274, engine, D_L04_00289278, D_L04_00289280, self->matrix.row[3].y,
                10000.0f);
        /* fall through */
    case 0:
    case 1:
    case 5:
        for (engine = 0; engine < 2; engine++)
            RatchetShipExhaust_EmitParticles__FiUiUiP31RatchetShipExhaust_JointStorageff(
                D_L04_00289274, engine + 4, D_L04_00289310, D_L04_00289318, self->matrix.row[3].y,
                10000.0f);
        break;
    }
}
