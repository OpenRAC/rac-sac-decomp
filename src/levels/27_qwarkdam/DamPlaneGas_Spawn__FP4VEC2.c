/* DamPlaneGas_Spawn__FP4VEC2 -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a gas cloud on the low ground under a point and starts or moves its sound.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

extern const MATRIX4 g_identityMatrix;
extern struct MobyType *D_L27_0020BA40;
extern unsigned int D_L27_00340FD0;

extern float DamPlane_GetLowHeight__Fv(void);
extern Moby *MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(const struct MobyType *type, unsigned int uid,
                                                           const MATRIX4 *mtx, unsigned int flags, void *data);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern unsigned int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos,
                                                                  float f0, float f1, int flag, float f2, float f3,
                                                                  float f4);
extern void SOUND_SetPosition__FUiPC4VEC3(unsigned int handle, const VEC3 *pos);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

void DamPlaneGas_Spawn__FP4VEC2(VEC2 *point)
{
    MATRIX4 mtx;
    Moby *gas;

    CopyMatrix(&mtx, &g_identityMatrix);
    mtx.row[3].x = point->x;
    mtx.row[3].z = point->y;
    mtx.row[3].y = DamPlane_GetLowHeight__Fv();
    gas = MOBY_CreateMoby__FPC8MobyTypeUiPC7MATRIX4UiPv(D_L27_0020BA40, 0, &mtx, 0xFF, 0);
    if (gas != 0) {
        if (!SOUND_IsHandleValid__FUi(D_L27_00340FD0)) {
            D_L27_00340FD0 = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xEDE273DE, &gas->pos, 1.0f, 1.0f,
                                                                           1, 1.0f, 1.0f, 1.0f);
        } else {
            SOUND_SetPosition__FUiPC4VEC3(D_L27_00340FD0, &gas->pos);
        }
    }
}
