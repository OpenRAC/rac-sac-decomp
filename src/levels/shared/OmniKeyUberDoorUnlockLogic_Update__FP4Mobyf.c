/* OmniKeyUberDoorUnlockLogic_Update__FP4Mobyf -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the logic is active, waits for the linked moby to reach mode 2 and
 * then goes back to mode 0.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    struct Moby **params;       /* 0x54, link to the watched moby */
} Moby;

void OmniKeyUberDoorUnlockLogic_Update__FP4Mobyf(Moby *self, float dt)
{
    Moby **link = self->params;

    if (self->mode == 1) {
        if ((*link)->mode == 2)
            self->mode = 0;
    }
}
