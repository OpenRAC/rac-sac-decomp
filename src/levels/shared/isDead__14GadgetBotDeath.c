/* isDead__14GadgetBotDeath -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether this is the machine's current state and the bot plays
 * another animation than 0x1D.
 */

typedef struct Moby Moby;

typedef struct StateMachine {
    int unk_00;                     /* 0x00 */
    struct GadgetBotDeath *current; /* 0x04 */
    char pad_08[8];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GadgetBotDeath {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} GadgetBotDeath;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);

int isDead__14GadgetBotDeath(GadgetBotDeath *self)
{
    if (self->machine->current != self)
        return 0;
    return MOBY_GetMobyAnim__FPC4Moby(self->machine->moby) != 0x1D;
}
