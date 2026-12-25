/* GadgetBotLever_FindFromOwner__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the live lever claimed by the given moby, or 0.
 */

typedef struct Moby Moby;

typedef struct LeverState {
    int pulled;                     /* 0x00 */
    char pad_04[0x18];
    Moby *claimer;                  /* 0x1C */
} LeverState;

typedef struct LeverParams {
    unsigned char toggle;           /* 0x00 */
} LeverParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    LeverParams *params;            /* 0x54 */
    LeverState *state;              /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
};

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;             /* 0x3C */
} MobyType;

extern MobyType *D_L20_00206A5C;

Moby *GadgetBotLever_FindFromOwner__FP4Moby(Moby *owner)
{
    unsigned int i;

    if (D_L20_00206A5C == 0)
        return 0;
    for (i = 0; i < D_L20_00206A5C->count; i++) {
        Moby *lever = &D_L20_00206A5C->mobys[i];

        if ((lever->flags & 1) && lever->state->claimer == owner)
            return lever;
    }
    return 0;
}
