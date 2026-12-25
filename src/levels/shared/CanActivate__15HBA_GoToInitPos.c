/* CanActivate__15HBA_GoToInitPos -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The state can start when the henchbot has no target, its moby has the field at
 * 0x5C set, the machine's word at 0x04 differs from the bot's word at 0x120 and
 * the moby's byte at 0x45 is not 1.
 */

typedef struct Moby Moby;

typedef struct BotVars {
    char pad_000[0x11C];
    Moby *target;               /* 0x11C */
    int unk_120;                /* 0x120 */
} BotVars;

struct Moby {
    char pad_00[0x45];
    unsigned char unk_45;       /* 0x45 */
    char pad_46[0x54 - 0x46];
    void *params;               /* 0x54 */
    BotVars *vars;              /* 0x58 */
    int unk_5C;                 /* 0x5C */
};

typedef struct StateMachine {
    char pad_00[0x4];
    int unk_04;                 /* 0x04 */
    char pad_08[0x10 - 0x8];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct HBA_GoToInitPos {
    char pad_00[0x4];
    StateMachine *machine;      /* 0x04 */
} HBA_GoToInitPos;

/* A one-byte truth value. */
typedef struct Bool { unsigned char value; } Bool;

int CanActivate__15HBA_GoToInitPos(HBA_GoToInitPos *self)
{
    StateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    BotVars *vars = moby->vars;
    Bool ready;

    ready.value = 0;
    if (vars->target == 0 && moby->unk_5C != 0 && machine->unk_04 != vars->unk_120) {
        ready.value = moby->unk_45 != 1;
    }
    return ready.value;
}
