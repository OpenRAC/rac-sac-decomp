/* Begin__19GadgetBotAggressive -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Snaps the bot into the animation of this state and clears the state's
 * transient data.
 */

typedef struct Moby Moby;

typedef struct StateData {
    float unk_00;                   /* 0x00 */
    int unk_04;                     /* 0x04 */
    int unk_08;                     /* 0x08 */
    float unk_0C;                   /* 0x0C */
} StateData;

typedef struct StateMachine {
    char pad_00[0xC];
    StateData *data;                /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GadgetBotAggressive {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} GadgetBotAggressive;

extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);

void Begin__19GadgetBotAggressive(GadgetBotAggressive *self)
{
    StateMachine *machine = self->machine;
    StateData *data = machine->data;

    MOBY_SnapMobyAnim__FP4MobyUif(machine->moby, 3, 0.0f);
    data->unk_00 = 0.0f;
    data->unk_04 = 0;
    data->unk_08 = 0;
    data->unk_0C = 0.0f;
}
