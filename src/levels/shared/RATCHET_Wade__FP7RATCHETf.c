/* RATCHET_Wade__FP7RATCHETf -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the hero as wading at the given water height. Unless the splash is
 * suppressed, a flat ripple and a splash are created where he stands.
 */

typedef struct { float x, y, z, w; } VEC4;
typedef struct VEC3 VEC3;
typedef struct SpriteFlatEmitParams SpriteFlatEmitParams;
typedef struct SplashParams SplashParams;

#define HERO_WADING (1LL << 40)
#define HERO_FLAG_32 (1LL << 32)
#define HERO_NO_SPLASH (1LL << 59)

typedef struct RATCHET {
    char pad_00[0x20];
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x220];
    long long flags;            /* 0x260 */
    char pad_268[0x91C];
    float waterHeight;          /* 0xB84 */
} RATCHET;

extern int D_L03_00295F7C;
extern const SpriteFlatEmitParams D_L03_003DA7F0;
extern const SplashParams D_L03_002D7F00;

extern void SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(int emitter, const VEC4 *pos, const VEC4 *normal, const SpriteFlatEmitParams *params);
extern void Splash_Create__FPC4VEC3PC12SplashParamsi(const VEC3 *pos, const SplashParams *params, int count);

void RATCHET_Wade__FP7RATCHETf(RATCHET *self, float height)
{
    VEC4 pos;

    self->waterHeight = height;
    self->flags |= HERO_WADING;
    self->flags &= ~HERO_FLAG_32;
    if (!(self->flags & HERO_NO_SPLASH)) {
        pos.x = self->pos.x;
        pos.z = self->pos.z;
        pos.y = height;
        pos.w = 1.0f;
        SparkSpriteNew_EmitNormFlat__FiPC4VEC4T1PC20SpriteFlatEmitParams(D_L03_00295F7C, &pos, &self->up, &D_L03_003DA7F0);
        Splash_Create__FPC4VEC3PC12SplashParamsi((const VEC3 *)&pos, &D_L03_002D7F00, 4);
    }
}
