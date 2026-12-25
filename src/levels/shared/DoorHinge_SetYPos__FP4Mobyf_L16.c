/* DoorHinge_SetYPos__FP4Mobyf -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a hinged door at a height, a little above the given one, and tells the door
 * that it has moved.
 */

typedef struct Moby {
    char pad_00[0x34];
    float height;                   /* 0x34 */
} Moby;

extern void DoorHinge_Moved__FP4Moby(Moby *moby);

void DoorHinge_SetYPos__FP4Mobyf(Moby *self, float height)
{
    self->height = height + 0.4f;
    DoorHinge_Moved__FP4Moby(self);
}
