/* CanActivate__26HenchbotHighStakes_RunCard -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the card run when the henchbot is a card runner that has not
 * delivered its card yet.
 */

typedef struct RunCardParams {
    char pad_00[0x40];
    unsigned char runsCard;         /* 0x40 */
} RunCardParams;

typedef struct RunCardVars {
    char pad_00[0x50];
    unsigned char done;             /* 0x50 */
} RunCardVars;

typedef struct Moby {
    char pad_00[0x54];
    RunCardParams *params;          /* 0x54 */
    RunCardVars *vars;              /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

int CanActivate__26HenchbotHighStakes_RunCard(State *self)
{
    Moby *moby = self->machine->moby;
    RunCardParams *params = moby->params;
    RunCardVars *vars = moby->vars;

    if (params->runsCard && !vars->done)
        return 1;
    return 0;
}
