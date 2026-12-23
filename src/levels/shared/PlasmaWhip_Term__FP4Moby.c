/* PlasmaWhip_Term__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts the plasma whip down: takes its jump attack off the player, fades the fire snake and stops the sound and the line.
 */

struct Moby;

typedef struct Line_Group {
    char pad_00[0x528];
} Line_Group;

typedef struct PLAYER {
    char pad_00[0x340];
    void (*jumpFire)(struct PLAYER *player, struct Moby *moby, unsigned int *buttons); /* 0x340 */
} PLAYER;

typedef struct PlasmaWhipState {
    PLAYER *player;                         /* 0x000 */
    unsigned int flags;                     /* 0x004 */
    Line_Group lines;                       /* 0x008 */
    float scale;                            /* 0x530 */
    struct Moby *fireSnake;                 /* 0x534 */
    int unk_538;                            /* 0x538 */
    unsigned int sound;                     /* 0x53C */
    unsigned char lineActive;               /* 0x540 */
} PlasmaWhipState;

typedef struct Moby {
    char pad_00[0x58];
    PlasmaWhipState *state;                 /* 0x58 */
} Moby;

extern void PlasmaWhip_JumpFire__FP6PLAYERP4MobyPUi(PLAYER *player, Moby *moby, unsigned int *buttons);
extern void FireSnake_Fade__FP4Moby(Moby *moby);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void PlasmaWhip_LineStop__FP10Line_Group(Line_Group *lines);

void PlasmaWhip_Term__FP4Moby(Moby *moby)
{
    PlasmaWhipState *state = moby->state;

    if (state->player->jumpFire == PlasmaWhip_JumpFire__FP6PLAYERP4MobyPUi) {
        state->player->jumpFire = 0;
    }
    if (state->fireSnake != 0) {
        FireSnake_Fade__FP4Moby(state->fireSnake);
    }
    MOBY_StopSound__FUi(state->sound);
    if (state->lineActive == 1) {
        PlasmaWhip_LineStop__FP10Line_Group(&state->lines);
    }
}
