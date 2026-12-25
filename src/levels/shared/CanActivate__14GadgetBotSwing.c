/* CanActivate__14GadgetBotSwing -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the bot may start to swing: not while it already swings, and for
 * bots other than the active one only while they are free.
 */

struct Moby;
struct GadgetBot;
struct StateMachine;

typedef struct State {
    struct State *next;             /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
    const void *table;              /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    struct GadgetBot *owner;        /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct GadgetBotVars {
    char pad_00[0x204];
    int busy;                       /* 0x204 */
} GadgetBotVars;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotVars *state;           /* 0x58 */
} Moby;

extern Moby *D_L04_00289A14;

int CanActivate__14GadgetBotSwing(State *self)
{
    Moby *moby = self->machine->moby;
    GadgetBotVars *vars = moby->state;

    if (self->machine->current == self)
        return 0;
    if (moby != D_L04_00289A14 && vars->busy)
        return 0;
    return 1;
}
