/* GadgetBot_FootSplash__FP4MobyUi -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a flat sprite and a splash under one foot bone of a bot, at the height of
 * the bot itself.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

struct SpriteFlatEmitParams;
struct SplashParams;

extern int D_L04_00289A30;
extern const struct SpriteFlatEmitParams D_L04_002CCD80;
extern const struct SplashParams D_L04_002CCDC8;
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC4 *pos, unsigned int bone, int a, int b);
extern void SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(int system, const VEC4 *pos,
    const VEC4 *direction, const struct SpriteFlatEmitParams *params);
extern void Splash_Create__FPC4VEC3PC12SplashParamsi(const VEC4 *pos, const struct SplashParams *params, int count);

void GadgetBot_FootSplash__FP4MobyUi(Moby *self, unsigned int bone)
{
    VEC4 pos;

    pos.w = 1.0f;
    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &pos, bone, 1, 0);
    pos.y = self->matrix.pos.y;
    SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(D_L04_00289A30, &pos, &self->matrix.forward,
        &D_L04_002CCD80);
    Splash_Create__FPC4VEC3PC12SplashParamsi(&pos, &D_L04_002CCDC8, 1);
}
