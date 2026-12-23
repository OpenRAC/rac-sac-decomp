/* UberDoor_CheckActivate__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player or one of the listed mobies opens the door.
 */

typedef struct Moby Moby;

extern int UberDoor_CheckPlayerActivate__FP4Moby(Moby *self);
extern int UberDoor_CheckMobiesActivate__FP4Moby(Moby *self);

int UberDoor_CheckActivate__FP4Moby(Moby *self)
{
    if (UberDoor_CheckPlayerActivate__FP4Moby(self))
        return 1;
    return UberDoor_CheckMobiesActivate__FP4Moby(self);
}
