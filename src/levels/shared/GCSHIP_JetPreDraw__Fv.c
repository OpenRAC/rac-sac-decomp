/* GCSHIP_JetPreDraw__Fv -- 368 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the two jets of the player's ship to their place on the ship's model,
 * updates each jet effect and draws its flare.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    VEC3 row[4];
} MATRIX43;

typedef struct {
    char pad_00[0x30];
    VEC3 prevPos;           /* 0x30 */
    VEC3 prevDir;           /* 0x3C */
    VEC3 pos;               /* 0x48 */
    VEC3 dir;               /* 0x54 */
    float unk_60[2];        /* 0x60 */
} JET_Effect;

typedef struct {
    float baseSize;         /* 0x00 */
} FLARE_ClusterConfig;

typedef struct {
    int unk_00;
    unsigned int color;     /* 0x04 */
    float size;             /* 0x08 */
    float sizeGrow;         /* 0x0C */
    FLARE_ClusterConfig flare;  /* 0x10 */
} JET_EffectConfig;

typedef struct {
    MATRIX43 offset;        /* 0x00 */
    char pad_30[0x30];
    JET_Effect effect;      /* 0x60 */
} GCSHIP_Jet;

typedef struct {
    void *moby;             /* 0x00 */
    char pad_04[0x1F4];
    GCSHIP_Jet jets[2];     /* 0x1F8 */
} GCSHIP;

extern GCSHIP g_gcship;
extern JET_EffectConfig D_L24_0035DE68;

extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *dst, const void *src);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(JET_Effect *effect, const JET_EffectConfig *config, float power);
struct DRAW_VertexUVColorPosF;
extern struct DRAW_VertexUVColorPosF *FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(void *verts, const void *cluster, const FLARE_ClusterConfig *config, int count, float size, const VEC3 *right, const VEC3 *up, const VEC3 *dir, const VEC3 *pos, unsigned int color);

static __inline__ void CopyVec(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void SetPlace(JET_Effect *effect, const VEC3 *pos, const VEC3 *dir)
{
    CopyVec(&effect->prevPos, &effect->pos);
    CopyVec(&effect->prevDir, &effect->dir);
    CopyVec(&effect->pos, pos);
    CopyVec(&effect->dir, dir);
}

static __inline__ void DrawFlare(const JET_Effect *effect, const JET_EffectConfig *config, const MATRIX43 *mtx, float power)
{
    FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(0, effect, &config->flare, 2,
        config->size + config->sizeGrow * power, &mtx->row[0], &mtx->row[1], &mtx->row[2], &effect->pos, config->color);
}

void GCSHIP_JetPreDraw__Fv(void)
{
    MATRIX43 ship;
    MATRIX43 mtx;
    int i;

    for (i = 0; i < 2; i++) {
        JET_Effect *effect = &g_gcship.jets[i].effect;

        VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&ship, g_gcship.moby);
        MatrixMul__FP8MATRIX43PC8MATRIX43T1(&mtx, &g_gcship.jets[i].offset, &ship);
        SetPlace(effect, &mtx.row[3], &mtx.row[2]);
        JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(effect, &D_L24_0035DE68, 0.0f);
        DrawFlare(effect, &D_L24_0035DE68, &mtx, 0.0f);
    }
}
