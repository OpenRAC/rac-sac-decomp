/* CollisionController_DisableEnemyColl__FP4MobyUi -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the second flag of the given slot, the same in the enabling and the disabling
 * function of the retail game.
 */

typedef struct Slot {
    int moby;                       /* 0x00 */
    int field_04;                   /* 0x04 */
    float dirX;                     /* 0x08 */
    float dirZ;                     /* 0x0C */
    unsigned int flags;             /* 0x10 */
    int vtable;                     /* 0x14 */
} Slot;

typedef struct Vars {
    Slot slots[16];                 /* 0x00 */
} Vars;

typedef struct Moby {
    char pad_00[0x58];
    Vars *vars;                     /* 0x58 */
} Moby;

void CollisionController_DisableEnemyColl__FP4MobyUi(Moby *moby, unsigned int index)
{
    moby->vars->slots[index].flags &= ~2;
}
