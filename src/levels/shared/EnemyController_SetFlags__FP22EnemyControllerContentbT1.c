/* EnemyController_SetFlags__FP22EnemyControllerContentbT1 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks twelve 0x20-byte controller entries; each non-null entry's node has
 * bit 5 and bit 6 of its flag word set or cleared from the two flag arguments.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_16F098.c.
 */

struct EnemyControllerNode {
    unsigned char pad0[0x64];
    int flags;               /* 0x64 */
};

struct EnemyControllerEntry {
    struct EnemyControllerNode *node;   /* 0x00 */
    unsigned char pad_04[0x1C];         /* 0x04..0x1F */
};

static inline void SetNodeFlag(struct EnemyControllerNode *n, int shift, int on)
{
    n->flags = (n->flags & ~(1 << shift)) | ((on & 1) << shift);
}

void EnemyController_SetFlags__FP22EnemyControllerContentbT1(struct EnemyControllerEntry *entries, int f5, int f6)
{
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (entries[i].node != 0) {
            SetNodeFlag(entries[i].node, 5, f5);
            SetNodeFlag(entries[i].node, 6, f6);
        }
    }
}
