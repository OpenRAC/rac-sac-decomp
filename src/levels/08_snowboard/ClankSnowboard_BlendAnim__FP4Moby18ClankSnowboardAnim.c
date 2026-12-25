/* ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records the requested snowboard animation and blends into it. When the mixed
 * ground animations were playing, the model leaves them first.
 */

struct Moby;

typedef struct VEC2 { float x, y; } VEC2;

typedef struct SnowboardState {
    char pad_000[0x1E];
    unsigned char onGround;     /* 0x01E */
    char pad_01F[0x31];
    float fallSpeed;            /* 0x050 */
    char pad_054[0x20];
    unsigned int vehicleFlags;  /* 0x074 */
    char pad_078[0x7C];
    float speed;                /* 0x0F4 */
    char pad_0F8[0x64];
    int anim;                   /* 0x15C */
    VEC2 mix;                   /* 0x160 */
    float mixSpeed;             /* 0x168 */
    int flags;                  /* 0x16C, 2 while the ground animations are mixed */
    int ammo;                   /* 0x170 */
} SnowboardState;

typedef struct MobySub {
    char pad_00[0x14];
    unsigned char lodLevel;     /* 0x14 */
} MobySub;

typedef struct Moby {
    char pad_00[0x48];
    MobySub *sub;               /* 0x48 */
    char pad_4C[0xC];
    SnowboardState *state;      /* 0x58 */
    char pad_5C[0x8];
    int flags;                  /* 0x64 */
} Moby;

extern void ClankSnowboard_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_GetNumMobyAnimations__FPC4Moby(const Moby *moby);
extern void MOBY_StopLoopingEventSounds__FP4Moby(Moby *moby);
extern void ANIM_SetLODLevel__FUi(unsigned int level);

void ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(Moby *moby, int anim)
{
    SnowboardState *state = moby->state;
    int wasMixing = (state->flags >> 1) & 1;

    state->anim = anim;
    state->flags &= ~2;
    if (!wasMixing) {
        ClankSnowboard_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.15f, 0, 1, 0.0f);
    } else if (anim < MOBY_GetNumMobyAnimations__FPC4Moby(moby)) {
        MOBY_StopLoopingEventSounds__FP4Moby(moby);
        moby->flags = (moby->flags & ~0x100) | ((((moby->flags >> 8) ^ 1) & 1) << 8);
        ANIM_SetLODLevel__FUi(moby->sub->lodLevel);
        ClankSnowboard_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.15f, 0, 1, 0.0f);
    }
}
