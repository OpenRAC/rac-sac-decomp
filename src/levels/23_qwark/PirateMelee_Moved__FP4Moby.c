/* PirateMelee_Moved__FP4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Relinks a melee pirate in the world grid after it moved and tells its
 * navigation data the new position.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct Navigate;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x14];
    struct Navigate *navigate;  /* 0x54 */
} Moby;

extern void PirateShared_Moved__FP4Moby(Moby *self);
extern void Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(struct Navigate *navigate, VEC4 *position);

void PirateMelee_Moved__FP4Moby(Moby *self)
{
    struct Navigate *navigate = self->navigate;

    PirateShared_Moved__FP4Moby(self);
    Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(navigate, &self->pos);
}
