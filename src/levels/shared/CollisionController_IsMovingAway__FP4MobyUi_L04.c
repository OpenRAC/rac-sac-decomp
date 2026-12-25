/* CollisionController_IsMovingAway__FP4MobyUi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns whether the given slot is moving away.
 */

struct Moby;

typedef struct Slot {
    struct Moby *moby;              /* 0x00 */
    void *field_04;                 /* 0x04 */
    float dirX;                     /* 0x08 */
    float dirZ;                     /* 0x0C */
    unsigned int flags;             /* 0x10 */
    const void *vtable;             /* 0x14 */
} Slot;

typedef struct Vars {
    Slot slots[16];                 /* 0x00 */
} Vars;

typedef struct Moby {
    char pad_00[0x58];
    Vars *vars;                     /* 0x58 */
} Moby;

int CollisionController_IsMovingAway__FP4MobyUi(Moby *moby, unsigned int index)
{
    return moby->vars->slots[index].flags & 1;
}
