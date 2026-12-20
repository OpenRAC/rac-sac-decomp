/* Level01PenDoorLock_Update__FP4Mobyf -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the player holds gadget 0x11, sets the lock's state flag and
 * destroys the pen door lock moby.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/LEVEL_08_1AC008.c (actor data and state shape).
 */

struct Moby;

extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

struct PenDoorState {
    unsigned char pad00[0x45];
    unsigned char flag45;           /* 0x45 */
};

struct PenDoorData {
    struct PenDoorState *state;     /* 0x00 */
};

struct Moby {
    unsigned char pad00[0x54];
    struct PenDoorData *data;       /* 0x54 */
};

void Level01PenDoorLock_Update__FP4Mobyf(struct Moby *self, float dt)
{
    struct PenDoorData *data = self->data;

    if (GADGET_PlayerHasGadget__FUi(0x11)) {
        data->state->flag45 = 1;
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
