/* CLANK_FootSplash__FP5CLANKUi -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a ripple and a splash on the water surface under one of Clank's feet.
 */

typedef struct Moby Moby;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct CLANK {
    char pad_000[0x20];
    VEC4 up; /* 0x020 */
    char pad_030[0x230];
    Moby *moby; /* 0x260 */
    char pad_264[0xD78];
    float waterHeight; /* 0xFDC */
} CLANK;

typedef struct SpriteFlatEmitParams SpriteFlatEmitParams;
typedef struct SplashParams SplashParams;

extern int D_L01_0026B32C; /* particle system of the ripple */
extern const SpriteFlatEmitParams D_L01_002AB2D0;
extern const SplashParams D_L01_002AB318;

extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, void *out, unsigned int bone, int a, int b);
extern void SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(int system, const VEC4 *pos,
    const VEC4 *normal, const SpriteFlatEmitParams *params);
extern void Splash_Create__FPC4VEC3PC12SplashParamsi(const void *pos, const SplashParams *params, int count);

void CLANK_FootSplash__FP5CLANKUi(CLANK *self, unsigned int bone)
{
    VEC4 pos;

    pos.w = 1.0f;
    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self->moby, &pos, bone, 1, 0);
    pos.y = self->waterHeight;
    SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(D_L01_0026B32C, &pos, &self->up,
        &D_L01_002AB2D0);
    Splash_Create__FPC4VEC3PC12SplashParamsi(&pos, &D_L01_002AB318, 1);
}
