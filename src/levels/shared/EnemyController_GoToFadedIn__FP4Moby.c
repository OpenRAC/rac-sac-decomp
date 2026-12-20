/* EnemyController_GoToFadedIn__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the moby fully faded in and clears two flag bits on each of its twelve linked mobies.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_01_16F160.c.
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
    float fade70;           /* 0x70 */
};

static inline void SetNodeFlag(struct EnemyControllerNode *n, int shift, int on)
{
    n->flags = (n->flags & ~(1 << shift)) | ((on & 1) << shift);
}

void EnemyController_GoToFadedIn__FP4Moby(struct Moby *self)
{
    struct EnemyControllerEntry *e;
    unsigned int i;

    self->fade70 = 255.0f;
    self->state45 = 1;
    e = self->entries;
    for (i = 0; i < 12; i++) {
        if (e->node != 0) {
            SetNodeFlag(e->node, 5, 0);
            SetNodeFlag(e->node, 6, 0);
        }
        e++;
    }
}
