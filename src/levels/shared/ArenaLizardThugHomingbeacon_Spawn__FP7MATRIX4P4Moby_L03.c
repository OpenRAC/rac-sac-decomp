/* ArenaLizardThugHomingbeacon_Spawn__FP7MATRIX4P4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a homing beacon moby at the given matrix and stores the owner
 * pointer into the new moby's field at offset 0x58. Returns the new moby.
 */

struct Moby;
struct MATRIX4;

extern struct Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int id, unsigned int uid,
                                                       const struct MATRIX4 *mtx, unsigned char flags);

struct Moby *ArenaLizardThugHomingbeacon_Spawn__FP7MATRIX4P4Moby(const struct MATRIX4 *mtx, struct Moby *owner)
{
    struct Moby *moby;
    struct Moby **slot;

    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x9CE6E098, 0x9CE6E098, mtx, 0);
    slot = *(struct Moby ***)((char *)moby + 0x58);
    *slot = owner;
    return moby;
}
