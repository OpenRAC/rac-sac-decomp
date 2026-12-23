/* DestroyMoby__27BoltThief_KnucklesKnockback -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Blows the thief up after a knockback, then lets it respawn, die for good or
 * disappear, depending on how it was placed.
 */

typedef struct State {
    int unk_00;
    struct StateMachine *machine;     /* +0x04 */
    const void *vtbl;                 /* +0x08 */
} State;

typedef struct BoltThiefParams {
    char pad_00[0x54];
    int unk_54;                       /* +0x54 */
    char pad_58[0x24];
    unsigned char unk_7C;             /* +0x7C */
} BoltThiefParams;

typedef struct BoltThiefContent {
    char pad_00[0x20C];
    State unk_20C;                    /* +0x20C */
    char pad_218[0xE0];
    State unk_2F8;                    /* +0x2F8 */
} BoltThiefContent;

typedef struct Moby {
    char pad_00[0x54];
    BoltThiefParams *params;          /* +0x54 */
    BoltThiefContent *content;        /* +0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                       /* +0x10 */
} StateMachine;

extern void BoltThief_Explode__FP4Moby(Moby *moby);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void BoltThief_Destroy__FP4MobybT1(Moby *moby, int a, int b);

void DestroyMoby__27BoltThief_KnucklesKnockback(State *self)
{
    Moby *moby = self->machine->moby;
    BoltThiefParams *params = moby->params;

    BoltThief_Explode__FP4Moby(moby);
    if (params->unk_7C)
        SetActiveState__12StateMachineP5State(self->machine, &moby->content->unk_20C);
    else if (params->unk_54)
        SetActiveState__12StateMachineP5State(self->machine, &moby->content->unk_2F8);
    else
        BoltThief_Destroy__FP4MobybT1(moby, 0, 1);
}
