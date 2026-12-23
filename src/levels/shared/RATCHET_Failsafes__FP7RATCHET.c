/* RATCHET_Failsafes__FP7RATCHET -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears three ratchet timer fields unless the ratchet state is one of the
 * states that keeps each of them.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/LEVEL_15_02FEF0.c.
 */

struct RatchetFS {
    char pad000[0x358];     /* 0x000 */
    int f358;               /* 0x358 */
    char pad35C[0xAB4 - 0x35C];
    short state;            /* 0xAB4 */
    char padAB6[0x2A];      /* 0xAB6..0xADF */
    int fAE0;               /* 0xAE0 */
    int fAE4;               /* 0xAE4 */
};

void RATCHET_Failsafes__FP7RATCHET(struct RatchetFS *o)
{
    if (!(o->state == 4 || o->state == 0x39 || o->state == 0x2F)) {
        o->fAE0 = 0;
    }
    {
        short st = o->state;
        if (!(st == 3 || st == 0x2E || st == 4 || st == 0x39
              || st == 0xC || st == 6 || st == 0x33)) {
            o->fAE4 = 0;
        }
    }
    {
        short st = o->state;
        if (!(st == 0x21 || st == 3 || st == 4 || st == 0x39
              || st == 0xC || st == 6 || st == 0x16 || st == 0x33
              || st == 0xD || st == 0xE || st == 0xF || st == 0x10
              || st == 0x2F)) {
            o->f358 = 0;
        }
    }
}
