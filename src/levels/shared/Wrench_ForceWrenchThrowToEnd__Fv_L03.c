/* Wrench_ForceWrenchThrowToEnd__Fv -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the throw of every active wrench.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;                             /* 0x80 bytes */

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int count;                      /* 0x3C */
} MobyType;

extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void Wrench_ForceWrenchThrowToEnd__FP4Moby(Moby *wrench);

void Wrench_ForceWrenchThrowToEnd__Fv(void)
{
    MobyType *type = MOBY_GetType__FUi(0x9707D8E6);

    if (type != 0) {
        Moby *end = type->mobys + type->count;
        Moby *moby;

        for (moby = type->mobys; moby != end; moby++) {
            if (moby->flags & 1)
                Wrench_ForceWrenchThrowToEnd__FP4Moby(moby);
        }
    }
}
