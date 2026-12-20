/* SuckCannonManager_Init__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the manager record attached to the moby, records the active
 * player in it, and raises the module's ready flag.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1B55A8.c.
 */

extern void *memset(void *p, int c, unsigned int n);

struct Rec {
    void *f0;                 /* 0x00 */
    char pad_04[0x27C - 4];
};

struct Moby {
    char pad_00[0x58];
    struct Rec *f58;          /* 0x58 */
};

extern void *g_pActivePlayer;
extern unsigned char D_L11_0028599C;

int SuckCannonManager_Init__FP4Moby(struct Moby *moby)
{
    struct Rec *r = moby->f58;

    memset(r, 0, 0x27C);
    r->f0 = g_pActivePlayer;
    D_L11_0028599C = 1;
    return 1;
}
