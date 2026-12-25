/* CollisionController_GetMoveAwayDir__FP4MobyUiP4VEC4 -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the horizontal direction in which the given slot moves away.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

struct Moby;

typedef struct Slot {
    struct Moby *moby;              /* 0x00 */
    void *field_04;                 /* 0x04 */
    VEC2 dir;                       /* 0x08 */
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

/* Spreads a direction of the ground plane over x and z. */
static __inline__ void SetFlat(VEC4 *out, const VEC2 *dir)
{
    out->y = 0.0f;
    out->x = dir->x;
    out->z = dir->y;
}

void CollisionController_GetMoveAwayDir__FP4MobyUiP4VEC4(Moby *moby, unsigned int index, VEC4 *out)
{
    SetFlat(out, &moby->vars->slots[index].dir);
}
