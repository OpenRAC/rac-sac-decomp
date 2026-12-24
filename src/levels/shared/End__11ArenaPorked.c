/* End__11ArenaPorked -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the porked state: clears the two flags it had raised on the enemy and starts the
 * delay before it can be porked again.
 */

typedef struct Moby {
    char pad_00[0x64];
    int flags; /* 0x64 */
} Moby;

typedef struct ArenaStateMachine {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} ArenaStateMachine;

typedef struct ArenaPorked {
    int unk_00;
    ArenaStateMachine *machine; /* 0x04 */
    char pad_08[8];
    float cooldown; /* 0x10 */
} ArenaPorked;

void End__11ArenaPorked(ArenaPorked *self)
{
    Moby *moby = self->machine->moby;

    moby->flags &= ~0x20;
    moby->flags &= ~0x400;
    self->cooldown = 0.5f;
}
