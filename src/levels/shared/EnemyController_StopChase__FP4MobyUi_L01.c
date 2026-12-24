/* EnemyController_StopChase__FP4MobyUi -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the chase state of one enemy entry in the moby's controller data:
 * if the entry's active bit is set, the bit is cleared, the chase count is
 * decremented, and the secondary flag is cleared when present.
 *
 * Adapted from rac-sac-decomp src/levels/shared/EnemyController_StopRanged__FP4MobyUi_L01.c.
 */

union EnemyFlags {
    unsigned short h;   /* 0x1A */
    unsigned char b[2]; /* b[0] = 0x1A, b[1] = 0x1B */
};

struct EnemyEntry {
    unsigned char reserved[0x1A];
    union EnemyFlags flags;
    unsigned char reserved_1c[4];
};

struct ControllerData {
    unsigned char reserved[0x194];
    unsigned char chase_count;   /* 0x194 */
};

struct Moby {
    unsigned char reserved[0x58];
    struct ControllerData *data;
};

void EnemyController_StopChase__FP4MobyUi(struct Moby *moby, unsigned int index)
{
    struct ControllerData *data = moby->data;
    struct EnemyEntry *enemy = (struct EnemyEntry *)((unsigned char *)data + index * 0x20);

    if (((enemy->flags.b[0] ^ 1) & 1) != 0)
        return;

    enemy->flags.h &= 0xFFFE;
    data->chase_count--;
    if (enemy->flags.h & 2)
        enemy->flags.h &= 0xFFFD;
}
