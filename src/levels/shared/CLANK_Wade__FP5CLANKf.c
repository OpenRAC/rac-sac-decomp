/* CLANK_Wade__FP5CLANKf -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes Clank wade: records the wade height and updates his flags, then,
 * unless flag 0x08000000 is set, emits a flat sprite and a splash at his
 * position, at that height.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct SpriteFlatEmitParams {
    float gravity;
    float radius;
} SpriteFlatEmitParams;

typedef struct CLANK {
    char pad_00[0x20];
    VEC4 vec_20;                    /* +0x20 */
    VEC3 pos_30;                    /* +0x30 */
    char pad_3C[0x264 - 0x3C];
    int flags_264;                  /* +0x264 */
    char pad_268[0xFDC - 0x268];
    float wade_FDC;                 /* +0xFDC */
} CLANK;

extern int D_L01_0026B32C;
extern SpriteFlatEmitParams D_L01_002AB348;
extern char D_L01_002AB330[];
extern void SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(int, const VEC4 *, const VEC4 *, const SpriteFlatEmitParams *);
extern void Splash_Create__FPC4VEC3PC12SplashParamsi(const VEC3 *, const void *, int);

void CLANK_Wade__FP5CLANKf(CLANK *self, float wade)
{
    VEC4 spark;

    self->wade_FDC = wade;
    self->flags_264 = (self->flags_264 | 0x100) & ~0x1;
    if (self->flags_264 & 0x08000000)
        return;

    spark.x = self->pos_30.x;
    spark.z = self->pos_30.z;
    spark.y = wade;
    spark.w = 1.0f;
    SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(D_L01_0026B32C, &spark, &self->vec_20, &D_L01_002AB348);
    Splash_Create__FPC4VEC3PC12SplashParamsi((const VEC3 *)&spark, D_L01_002AB330, 3);
}
