/* TangleVine_IsTargeted__FP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether one of the vines with flag 1 set has the given moby as its target.
 */

typedef struct TangleVineState {
    struct Moby *target;            /* 0x00 */
} TangleVineState;

typedef struct Moby {
    char pad_00[0x58];
    TangleVineState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;                             /* 0x80 */

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;             /* 0x3C */
} MobyType;

extern MobyType *D_L01_0026CA84;

int TangleVine_IsTargeted__FP4Moby(Moby *moby)
{
    MobyType *type = D_L01_0026CA84;
    unsigned int i;

    for (i = 0; i < type->count; i++) {
        Moby *vine = &type->mobys[i];

        if ((vine->flags & 1) && moby == vine->state->target)
            return 1;
    }
    return 0;
}
