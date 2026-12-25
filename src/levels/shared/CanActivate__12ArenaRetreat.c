/* CanActivate__12ArenaRetreat -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the retreat is the active state and still on its way.
 */

typedef struct RetreatData {
    char pad_00[0x14];
    int moving;                     /* 0x14 */
} RetreatData;

typedef struct ArenaStateMachine {
    char pad_00[0x4];
    void *current;                  /* 0x04 */
    char pad_08[0x4];
    RetreatData *data;              /* 0x0C */
} ArenaStateMachine;

typedef struct ArenaRetreat {
    int unk_00;
    ArenaStateMachine *machine;     /* 0x04 */
} ArenaRetreat;

int CanActivate__12ArenaRetreat(ArenaRetreat *self)
{
    if (self->machine->current == self)
        return self->machine->data->moving == 1;
    return 0;
}
