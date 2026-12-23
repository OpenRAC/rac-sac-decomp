/* EnemyDropship_AnyActive__Fv -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether any enemy dropship of the level is in use and in its active mode.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x1E];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys;          /* 0x3C */
} MobyType;

extern MobyType *D_L08_001F005C;

int EnemyDropship_AnyActive__Fv(void)
{
    MobyType *type = D_L08_001F005C;
    unsigned int i;

    for (i = 0; i < type->numMobys; i++) {
        if ((type->mobys[i].flags & 1) && type->mobys[i].mode == 1)
            return 1;
    }
    return 0;
}
