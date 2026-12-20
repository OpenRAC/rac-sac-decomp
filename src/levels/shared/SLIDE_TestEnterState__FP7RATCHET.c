/* SLIDE_TestEnterState__FP7RATCHET -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests the slide-enter flag on the ratchet and, when it is set and a
 * pending value is present, moves the ratchet into the slide state and
 * records the value in the shared slide global.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0517A8.c.
 */

typedef unsigned long long u64;

typedef struct {
    char pad0[0x260];        /* 0x000 */
    u64 flags;               /* 0x260 */
    char pad1[0xAB6 - 0x268];
    short state;             /* 0xAB6 */
    char pad2[0xB8C - 0xAB8];
    int value;               /* 0xB8C */
} Ratchet;

typedef struct {
    char pad[0x2c];
    int record;              /* 0x2C */
    int value;               /* 0x30 */
} SlideGlobal;

extern SlideGlobal D_L03_003DDE38;

int SLIDE_TestEnterState__FP7RATCHET(Ratchet *ratchet)
{
    if ((ratchet->flags & ((u64)0x8000 << 24)) == 0) {
        ratchet->value = 0;
        return 0;
    }
    if (ratchet->value == 0)
        return 0;
    ratchet->state = 24;
    D_L03_003DDE38.record = ratchet->value;
    D_L03_003DDE38.value = 0;
    return ratchet->value;
}
