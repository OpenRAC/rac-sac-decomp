/* Reset__15BoneOrbiterType -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Kills and detaches every bone orbiter of the pool and clears the count of active ones.
 */

struct Moby;

typedef struct BoneOrbiterMethod {
    short offset;
    short pad_02;
    void (*call)(void *self, struct Moby *moby);
} BoneOrbiterMethod;

typedef struct BoneOrbiterDetachMethod {
    short offset;
    short pad_02;
    int (*call)(void *self, struct Moby *moby);
} BoneOrbiterDetachMethod;

typedef struct BoneOrbiterTable {
    BoneOrbiterMethod slot0;
    BoneOrbiterMethod postAnimCallback; /* 0x08 */
    BoneOrbiterMethod killEffect;     /* 0x10 */
    BoneOrbiterMethod attachEffect;   /* 0x18 */
    BoneOrbiterDetachMethod detachEffect; /* 0x20 */
} BoneOrbiterTable;

typedef struct BoneOrbiter {
    char pad_00[0x8];
    const BoneOrbiterTable *table;    /* 0x08 */
    char pad_0C[0x24];
    struct Moby *moby;          /* 0x30 */
} BoneOrbiter;

extern BoneOrbiter D_L05_00336CC0[14];
extern int D_L05_002039A0;

void Reset__15BoneOrbiterType(void)
{
    unsigned int i;

    for (i = 0; i < 14; i++) {
        BoneOrbiter *it = &D_L05_00336CC0[i];

        it->table->killEffect.call((char *)it + it->table->killEffect.offset, it->moby);
        it->table->detachEffect.call((char *)it + it->table->detachEffect.offset, it->moby);
    }
    D_L05_002039A0 = 0;
}
