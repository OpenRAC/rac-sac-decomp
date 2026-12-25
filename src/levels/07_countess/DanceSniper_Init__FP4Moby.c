/* DanceSniper_Init__FP4Moby -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the laser sight of the sniper, resets the aim height and its sound
 * handle, starts animation 0 and clears one flag of its object.
 */

typedef struct SniperState {
    char laser[0x50];               /* 0x00 */
    int sound;                      /* 0x50 */
} SniperState;

typedef struct Object {
    char pad_000[0x130];
    unsigned long long flags;       /* 0x130 */
} Object;

typedef struct Moby {
    char pad_00[0x4C];
    Object *object;                 /* 0x4C */
    char pad_50[0x8];
    SniperState *state;             /* 0x58 */
} Moby;

typedef struct AimSettings {
    float height;                   /* 0x00 */
} AimSettings;

extern int D_L07_0025B158;
extern AimSettings D_L07_0025B15C;
extern const char D_L07_002991A8[];
extern int G_invalidSoundHandle;
extern void DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi(void *group, const void *config, int system);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

int DanceSniper_Init__FP4Moby(Moby *self)
{
    SniperState *state = self->state;

    DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi(state->laser, D_L07_002991A8, D_L07_0025B158);
    D_L07_0025B15C.height = 0.45f;
    state->sound = G_invalidSoundHandle;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    if (self->object != 0) {
        self->object->flags &= ~(1LL << 49);
    }
    return 1;
}
