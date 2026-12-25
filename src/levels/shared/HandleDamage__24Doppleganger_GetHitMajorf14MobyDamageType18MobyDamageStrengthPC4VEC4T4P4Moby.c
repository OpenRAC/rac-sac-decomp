/* HandleDamage__24Doppleganger_GetHitMajorf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a hit that suits this reaction: lowers the health and, unless the reaction
 * is already running or ran too recently, starts it with a knockback. Returns 2 for
 * a hit that was taken and -1 for one left to the other states.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Navigate Navigate;
typedef struct LaunchAnims LaunchAnims;

typedef struct GetHitConfig {
    char pad_00[4];
    float repeatDelay;              /* 0x04 */
} GetHitConfig;

typedef struct DopplegangerState {
    float health;                   /* 0x00 */
    char pad_04[0x39];
    unsigned char revealed;         /* 0x3D */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x54];
    Navigate *navigate;             /* 0x54 */
    DopplegangerState *state;       /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[4];
    void *active;                   /* 0x04 */
    char pad_08[8];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Doppleganger_GetHitMajor {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[4];
    GetHitConfig *config;           /* 0x0C */
    char pad_10[4];
    unsigned int startFrame;        /* 0x14 */
    unsigned char revealed;         /* 0x18 */
    int minStrength;                /* 0x1C */
    unsigned int damageTypes;       /* 0x20 */
} Doppleganger_GetHitMajor;

extern unsigned int g_frameCount;
extern const float D_L19_002BA7B0[];
extern const float D_L19_002BA7C0[];
extern const LaunchAnims D_L19_002BA7D0;

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, void *state);
extern void StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
    Doppleganger_GetHitMajor *self, Navigate *navigate, float a, float b, float c,
    const VEC4 *pos, const VEC4 *dir, Moby *source, const LaunchAnims *anims);

static __inline__ int IsStrongEnough(Doppleganger_GetHitMajor *self, int strength)
{
    return strength >= self->minStrength;
}

int HandleDamage__24Doppleganger_GetHitMajorf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    Doppleganger_GetHitMajor *self, float damage, int type, int strength,
    const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    Moby *moby = self->machine->moby;
    DopplegangerState *state = moby->state;

    if (state->revealed == self->revealed && IsStrongEnough(self, strength)
        && ((1 << type) & self->damageTypes)) {
        Navigate *navigate = moby->navigate;

        state->health -= damage;
        if (self->machine->active != self) {
            if ((float)(g_frameCount - self->startFrame) > self->config->repeatDelay) {
                SetActiveState__12StateMachineP5State(self->machine, self);
                StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
                    self, navigate, 10.0f, D_L19_002BA7B0[strength], D_L19_002BA7C0[strength],
                    pos, dir, source, &D_L19_002BA7D0);
            }
        }
        return 2;
    }
    return -1;
}
