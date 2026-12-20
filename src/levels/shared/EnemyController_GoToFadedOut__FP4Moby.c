/* EnemyController_GoToFadedOut__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the fade-out state on the enemy and clears or sets flag bits on up
 * to twelve child records taken from its table.
 *
 * Adapted from rac5-sm src/levels/shared/LEVEL_01_16F100.c.
 */

struct EnemyControllerNode {
    char pad0[0x64];
    int flags;              /* 0x64 */
};

struct EnemyControllerEntry {
    struct EnemyControllerNode *node;   /* 0x00 */
    char pad04[0x1C];                   /* stride 0x20 */
};

struct Moby {
    char pad0[0x45];
    unsigned char state45;  /* 0x45 */
    char pad46[0x12];
    struct EnemyControllerEntry *entries;   /* 0x58 */
    char pad5C[0x14];
    int fade70;             /* 0x70 */
};

static inline void SetNodeFlag(struct EnemyControllerNode *n, int shift, int on)
{
    n->flags = (n->flags & ~(1 << shift)) | ((on & 1) << shift);
}

void EnemyController_GoToFadedOut__FP4Moby(struct Moby *self)
{
    struct EnemyControllerEntry *e;
    unsigned int n;

    e = self->entries;
    self->fade70 = 0;
    self->state45 = 2;
    n = 0;
    do {
        n++;
        if (e->node != 0) {
            SetNodeFlag(e->node, 5, 1);
            SetNodeFlag(e->node, 6, 0);
        }
        e++;
    } while (n < 12);
}
