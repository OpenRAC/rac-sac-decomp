/* Arena4_EnemyFlingTowel__FP4Moby -- 476 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws the towel off an enemy: hides its towel mesh, spawns a loose towel of
 * the right size and covers the enemy with a censor bar.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00, right, forward, up, position */
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                        /* 0x30 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    char pad_44[0x20];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct CensorBarConfig {
    char pad_00[0x18];
} CensorBarConfig;

typedef struct TowelConfig {
    unsigned int enemyType;                 /* 0x00 */
    CensorBarConfig censorBar;              /* 0x04 */
    float towelScale;                       /* 0x1C */
} TowelConfig;

extern unsigned char D_L21_0028D188;
extern const TowelConfig D_L21_002CC2E8[4];

extern int Arena4_EnemyIsToweled__FP4Moby(Moby *moby);
extern void CensorBar_Spawn__FP4MobyPC15CensorBarConfig(Moby *moby, const CensorBarConfig *config);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id,
    const MATRIX4 *matrix, int form);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned int group, int visible);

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

static __inline__ VEC4 *Row(MATRIX4 *m, int index)
{
    return &m->row[index];
}

static __inline__ void Scale(VEC4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void ScaleMatrix(MATRIX4 *m, float s)
{
    Scale(Row(m, 0), s);
    Scale(Row(m, 1), s);
    Scale(Row(m, 2), s);
}

void Arena4_EnemyFlingTowel__FP4Moby(Moby *moby)
{
    if (Arena4_EnemyIsToweled__FP4Moby(moby) && (!D_L21_0028D188 || (moby->flags & 8))) {
        MATRIX4 matrix;
        unsigned int i;

        CopyMatrix(&matrix, &moby->matrix);
        for (i = 0; i < 4; i++) {
            if (D_L21_002CC2E8[i].enemyType == moby->type->id) {
                CensorBar_Spawn__FP4MobyPC15CensorBarConfig(moby,
                    &D_L21_002CC2E8[i].censorBar);
                ScaleMatrix(&matrix, D_L21_002CC2E8[i].towelScale);
                MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x815623F9, 0x815623F9, &matrix, 0);
            }
        }
        MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 1, 0);
    }
}
