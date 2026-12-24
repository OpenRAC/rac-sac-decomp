/* Level01UberDoorUnlockLogic_AddMobyThatMustDie__FP4MobyT0 -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a moby to the list of those that must die before the door unlocks, and
 * locks the door.
 */

typedef struct DoorParams {
    struct Moby *targets[12];       /* 0x00 */
} DoorParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x0D];
    DoorParams *params;             /* 0x54 */
} Moby;

void Level01UberDoorUnlockLogic_AddMobyThatMustDie__FP4MobyT0(Moby *self, Moby *target)
{
    self->params->targets[self->phase] = target;
    self->mode = 1;
    self->phase++;
}
