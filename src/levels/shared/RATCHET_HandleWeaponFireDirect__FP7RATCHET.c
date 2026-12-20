/* RATCHET_HandleWeaponFireDirect__FP7RATCHET -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the player's two weapon-fire callbacks while the controlled flag is set,
 * then resets or advances the fire state from their results.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_03DE90.c.
 */
typedef struct Ratchet Ratchet;

struct Ratchet {
    char pad00[0x168];
    float f168;              /* 0x168 */
    char pad16C[0x260 - 0x16C];
    unsigned long long flags260;  /* 0x260 */
    char pad268[0x338 - 0x268];
    int (*fn338)(Ratchet *, void *, unsigned short *);
    int (*fn33C)(Ratchet *, void *);
    char pad340[0x344 - 0x340];
    int w344;                /* 0x344 */
    char pad348[0x371 - 0x348];
    unsigned char b371;      /* 0x371 */
    char pad372[0x374 - 0x372];
    int w374;                /* 0x374 */
    int w378;                /* 0x378 */
    char pad37C[0x3B4 - 0x37C];
    void *p3B4;              /* 0x3B4 */
    char pad3B8[0xAB4 - 0x3B8];
    short sAB4;              /* 0xAB4 */
    short sAB6;              /* 0xAB6 */
};

extern int WEAPON_GetCurrWeapMode__FP6PLAYER(Ratchet *p);

static __inline__ long long IsLive(Ratchet *p)
{
    long long r;
    int t;

    r = 0;
    if (p->b371 != 0) {
        t = p->w344 != 1;
        r = t;
    }
    return r;
}

void RATCHET_HandleWeaponFireDirect__FP7RATCHET(Ratchet *p)
{
    unsigned short out;
    int r;
    int cur;

    if (p->p3B4 == 0) {
        return;
    }
    if (p->fn338 == 0) {
        return;
    }
    if (p->fn33C == 0) {
        return;
    }
    if ((p->flags260 & 0x2000000000ull) == 0) {
        return;
    }
    if ((IsLive(p) & 0xFF) == 0) {
        return;
    }
    r = p->fn338(p, p->p3B4, &out);
    if (r == 2) {
        if (p->sAB4 == 0x37) {
            p->sAB6 = 0;
        }
        return;
    }
    if (r != 1 && r != 3) {
        return;
    }
    cur = p->fn33C(p, p->p3B4);
    if (cur == 0) {
        return;
    }
    if (p->w374 != cur) {
        p->w378 = p->w374;
        p->w374 = cur;
    }
    if (r == 3) {
        p->sAB6 = out;
        return;
    }
    if (WEAPON_GetCurrWeapMode__FP6PLAYER(p) != 3) {
        return;
    }
    if (p->f168 < 0.01f) {
        p->sAB6 = cur == 2 ? 0x37 : 0x31;
    }
}
