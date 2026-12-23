/* NotKitten_Reset__Fv -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys every live moby of the NotKitten type.
 */

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0x0C];
    Moby *mobys;                /* 0x0C */
    char pad_10[0x2C];
    unsigned int mobyCount;     /* 0x3C */
} MobyType;

extern struct MobyType *MOBY_GetType__FUi(unsigned int id);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);

void NotKitten_Reset__Fv(void)
{
    MobyType *type = MOBY_GetType__FUi(0xD4B2D807);
    unsigned int i;

    for (i = 0; i < type->mobyCount; i++) {
        if (type->mobys[i].flags & 1)
            MOBY_DestroyMoby__FP4MobybN21(&type->mobys[i], 1, 1, 1);
    }
}
