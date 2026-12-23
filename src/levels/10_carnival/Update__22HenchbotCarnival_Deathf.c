/* Update__22HenchbotCarnival_Deathf -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the launch of the dying henchbot and, when it has landed, blows it up
 * and removes it.
 */

typedef struct LaunchAnims {
    unsigned char anim;  /* 0x00 */
    unsigned char unk_01;
    unsigned char unk_02;
    unsigned char blend; /* 0x03, hundredths of a second */
} LaunchAnims;

typedef struct Launch {
    char pad_00[0x34];
} Launch;

typedef struct BotState {
    char pad_00[0x20];
    Launch launch; /* 0x20 */
} BotState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase; /* 0x46 */
    char pad_47[0x11];
    BotState *state;     /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

extern LaunchAnims D_L10_002AE588;

extern int Launch_AnimUpdate__FP6LaunchP4MobyfPUcG11LaunchAnims(Launch *launch, Moby *moby, float blend, unsigned char *phase, LaunchAnims anims);
extern void HenchbotShared_Explode__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void Update__22HenchbotCarnival_Deathf(State *self, float dt)
{
    Moby *moby = self->machine->moby;
    BotState *state = moby->state;
    LaunchAnims anims = D_L10_002AE588;

    if (Launch_AnimUpdate__FP6LaunchP4MobyfPUcG11LaunchAnims(&state->launch, moby, 0.4f, &moby->phase, anims)) {
        HenchbotShared_Explode__FP4Moby(moby);
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
}
