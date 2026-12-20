/* GU_FreezeEnemy__FP4MobybT0Uc -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets or clears the frozen state of an enemy: on one entry of the other
 * moby's 32-byte table when a moby and an index are given, otherwise on the
 * enemy itself, and always in a second flag bit of the enemy.
 */

typedef struct MobyEntry {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} MobyEntry;

typedef struct Moby {
    char pad_00[0x58];
    MobyEntry *entries;             /* 0x58 */
    char pad_5C[8];
    unsigned int bits_0 : 4;        /* 0x64 */
    unsigned int frozen : 1;
    unsigned int bits_5 : 6;
    unsigned int frozenAlso : 1;
    unsigned int bits_12 : 20;
} Moby;

static __inline__ MobyEntry *GetEntry(Moby *moby, int index)
{
    return &moby->entries[index];
}

void GU_FreezeEnemy__FP4MobybT0Uc(Moby *moby, int freeze, Moby *other, unsigned char index)
{
    if (other && index != 0xFF) {
        if (freeze)
            GetEntry(other, index)->flags |= 8;
        else
            GetEntry(other, index)->flags &= ~8;
    } else {
        moby->frozen = freeze;
    }
    moby->frozenAlso = freeze;
}
