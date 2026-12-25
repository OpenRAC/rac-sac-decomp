/* GetDesiredState__16CasinoGuard_Talk -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the talk state until the conversation is over, then asks for the default
 * state of the machine.
 */

typedef struct StateMachine StateMachine;

typedef struct CasinoGuard_Talk {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
    char pad_08[0xC];
    unsigned char done; /* 0x14 */
} CasinoGuard_Talk;

extern void *GetDesiredStateDefault__12StateMachine(StateMachine *self);

void *GetDesiredState__16CasinoGuard_Talk(CasinoGuard_Talk *self)
{
    if (self->done)
        return GetDesiredStateDefault__12StateMachine(self->machine);
    return self;
}
