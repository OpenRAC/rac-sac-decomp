/* IsActive__14GadgetBotSwing -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the swing point in use while the bot swings, or nothing.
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

typedef struct GadgetBot {
    char pad_00[0x68];
    int phase;                      /* 0x68 */
    struct Moby *swing;             /* 0x6C */
    char pad_70[0x20];
    float rangeSq;                  /* 0x90 */
} GadgetBot;

struct Moby *IsActive__14GadgetBotSwing(State *self)
{
    if (self->machine->current == self)
        return self->machine->owner->swing;
    return 0;
}
