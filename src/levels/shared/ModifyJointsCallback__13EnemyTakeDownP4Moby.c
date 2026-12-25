/* ModifyJointsCallback__13EnemyTakeDownP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the animation translator adjust the joints of the moby, unless the translator
 * has been stopped for good.
 */

struct Moby;

typedef struct AnimTranslator {
    char pad_00[0x74];
    unsigned char ended;        /* 0x74 */
} AnimTranslator;

typedef struct EnemyMachine {
    char pad_00[0xC];
    AnimTranslator *translator; /* 0x0C */
} EnemyMachine;

typedef struct EnemyTakeDown {
    char pad_00[0x4];
    EnemyMachine *machine;      /* 0x04 */
} EnemyTakeDown;

extern void AnimTranslator_ModifyJoints__FP14AnimTranslatorP4Moby(AnimTranslator *translator, struct Moby *moby);

void ModifyJointsCallback__13EnemyTakeDownP4Moby(EnemyTakeDown *self, struct Moby *moby)
{
    EnemyMachine *machine = self->machine;

    if (machine->translator->ended == 0)
        AnimTranslator_ModifyJoints__FP14AnimTranslatorP4Moby(machine->translator, moby);
}
