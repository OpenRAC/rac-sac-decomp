/* ArenaSpiderBot_PostAnimCallback__FP4Moby -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs after the animation of the spider bot: updates its state machine and its
 * effects, then stores the world positions of its four feet.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;


typedef struct SpiderBotState {
    char pad_000[0x50];
    VEC3 feet[4];                   /* 0x050 */
    unsigned char feetValid;        /* 0x080 */
    char pad_081[0xA7];
    char machine[0x340];            /* 0x128 */
    char effects[4];                /* 0x468 */
} SpiderBotState;

typedef struct Moby {
    char pad_00[0x58];
    SpiderBotState *state;          /* 0x58 */
} Moby;

extern const unsigned int D_L03_002D59F0[];

extern void PostAnimCallback__12StateMachineP4Moby(void *machine, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(void *effects, Moby *moby);
extern void MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(const Moby *moby, VEC3 *out, unsigned int bone, int a, int b);

void ArenaSpiderBot_PostAnimCallback__FP4Moby(Moby *self)
{
    SpiderBotState *state = self->state;
    unsigned int i;

    PostAnimCallback__12StateMachineP4Moby(state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(state->effects, self);
    for (i = 0; i < 4; i++)
        MOBY_GetBoneWorldPos__FPC4MobyP4VEC3UibT3(self, &state->feet[i], D_L03_002D59F0[i], 1, 0);
    state->feetValid = 1;
}
