/* SWIM_Start__FP7RATCHETf -- 324 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Puts the hero into the swimming state: plays the splash sound and animation, folds the
 * helipack, emits two splash rings and settles the height at the water level.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct EasedValue {
    float value;                            /* 0x00 */
    float target;                           /* 0x04 */
    float speed;                            /* 0x08 */
} EasedValue;

typedef struct SpriteEmitParams SpriteEmitParams;
typedef struct Moby Moby;

typedef struct RATCHET {
    char pad_000[0x30];
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0x74];
    float field_B0;                         /* 0x0B0 */
    char pad_0B4[0x120];
    EasedValue easedHeight;                 /* 0x1D4 */
    char pad_1E0[0x80];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x58];
    float field_2BC;                        /* 0x2BC */
    char pad_2C0[0xFC];
    int anim;                               /* 0x3BC */
    char pad_3C0[0x6FA];
    unsigned short field_ABA;               /* 0xABA */
    char pad_ABC[0xD8];
    Moby *helipack;                         /* 0xB94 */
} RATCHET;

extern void *G_pPlayerSplashSound;
/* The handle of a registered particle system. */
typedef struct ParticleSystemRef { int handle; } ParticleSystemRef;

extern ParticleSystemRef D_L03_00296A88;
extern ParticleSystemRef D_L03_00296A8C;
extern const SpriteEmitParams D_L03_002D8C10;
extern const SpriteEmitParams D_L03_002D8C60;
extern void MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(Moby *moby, void *sound, void *handle, int a, int b, void *c, int d, void *e);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void Helipack_Contract__FP4Moby(Moby *moby);
extern void SparkSpriteNew_CircleSpawn__FiPC4VEC3PC16SpriteEmitParamsff(int system, const VEC3 *pos, const SpriteEmitParams *params, float minAngle, float maxAngle);
extern void WEAPON_SetNextWeapon__FP6PLAYERUi(RATCHET *player, unsigned int weapon);

void SWIM_Start__FP7RATCHETf(RATCHET *self, float speed)
{
    MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(self->moby, G_pPlayerSplashSound, 0, 0, 0, 0, 0, 0);
    self->field_ABA = 0;
    self->anim = 0x24;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x24, 0.3f, 0, 1, 0.0f);
    if (self->helipack != 0) {
        Helipack_Contract__FP4Moby(self->helipack);
    }
    self->easedHeight.value = self->easedHeight.target = self->pos.y;
    SparkSpriteNew_CircleSpawn__FiPC4VEC3PC16SpriteEmitParamsff(D_L03_00296A88.handle, &self->pos, &D_L03_002D8C10, 0.52359879f, 1.04719758f);
    SparkSpriteNew_CircleSpawn__FiPC4VEC3PC16SpriteEmitParamsff(D_L03_00296A8C.handle, &self->pos, &D_L03_002D8C60, 1.04719758f, 1.48352981f);
    self->easedHeight.speed = speed;
    self->field_B0 = 0.0f;
    self->field_2BC = 60.0f * (1.0f / 50.0f);
    WEAPON_SetNextWeapon__FP6PLAYERUi(self, 1);
}
