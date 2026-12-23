/* CanActivate__21HenchbotCarnival_Bite -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The bite can start when the henchbot is less than one unit away from the
 * enemy target, measured on the ground.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
} Moby;

typedef struct Unit {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} Unit;

typedef struct HenchbotCarnival_Bite {
    char pad_00[4];
    Unit *unit;                     /* 0x04 */
} HenchbotCarnival_Bite;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *position);

int CanActivate__21HenchbotCarnival_Bite(HenchbotCarnival_Bite *self)
{
    Moby *moby = self->unit->moby;
    VEC3 target;
    float dx, dz;

    ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
    dx = moby->position.x - target.x;
    dz = moby->position.z - target.z;
    return dx * dx + dz * dz < 1.0f;
}
