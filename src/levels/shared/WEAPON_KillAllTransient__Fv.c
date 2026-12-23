/* WEAPON_KillAllTransient__Fv -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys every active moby of the transient weapon type.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys;          /* 0x3C */
} MobyType;

extern MobyType *MOBY_GetType__FUi(unsigned int id);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void WEAPON_KillAllTransient__Fv(void)
{
    MobyType *type = MOBY_GetType__FUi(0xA6FC50BB);
    Moby *moby = type->mobys;
    unsigned int i;

    for (i = 0; i < type->numMobys; i++, moby++) {
        if (moby->flags & 1) {
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        }
    }
}
