/* RATCHET_FootSplash__FP7RATCHETUi -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a splash, a flat ripple and a ring of drops on the water at one of Ratchet's
 * feet.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct Moby Moby;

typedef struct RATCHET {
    char pad_000[0x20];
    VEC4 up;                                /* 0x020 */
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0x224];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x920];
    float waterHeight;                      /* 0xB84 */
} RATCHET;

extern const char D_L03_002D7F00[];
extern const char D_L03_003DA7F0[];
extern const char D_L03_002D7F68[];
extern int D_L03_00295F7C;
extern int D_L03_00295F84;
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int flag1, int flag2);
extern void Splash_Create__FPC4VEC3PC12SplashParamsi(const VEC3 *pos, const void *params, int count);
extern void SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(int system, const VEC4 *pos, const VEC4 *normal, const void *params);
extern void SparkSpriteNew_CircleSpawn__FiPC4VEC3PC16SpriteEmitParamsff(int system, const VEC3 *pos, const void *params, float step, float angle);

void RATCHET_FootSplash__FP7RATCHETUi(RATCHET *self, unsigned int bone)
{
    VEC4 foot;
    VEC3 center;

    foot.w = 1.0f;
    MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self->moby, (VEC3 *)&foot, bone, 1, 0);
    foot.y = self->waterHeight;
    Splash_Create__FPC4VEC3PC12SplashParamsi((const VEC3 *)&foot, D_L03_002D7F00, 4);
    SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(D_L03_00295F7C, &foot, &self->up, D_L03_003DA7F0);
    center.x = self->pos.x;
    center.z = self->pos.z;
    center.y = self->waterHeight;
    SparkSpriteNew_CircleSpawn__FiPC4VEC3PC16SpriteEmitParamsff(D_L03_00295F84, &center, D_L03_002D7F68, 1.04719758f, 1.48352981f);
}
