/* CrateAmmo_CreateMostNeededAmmo__FP4MobyPUcP6PLAYER -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the ammo id to spawn from a crate: first the preset id when the
 * player can use it, otherwise a search over up to eight candidate ids.
 * The accepted id is written to the output byte.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_15F438.c.
 */

typedef struct PLAYER PLAYER;

typedef struct Hist {
    unsigned char b[11];
} Hist;

typedef struct Pick {
    char pad_00[0x10];
    unsigned char b_10;
    unsigned char b_11;
    unsigned char b_12;
} Pick;

typedef struct Moby {
    char pad_00[0x54];
    Pick *pick_54;
} Moby;

typedef struct GadgetDef {
    char pad_00[0x48];
    unsigned int f_48;
} GadgetDef;

extern int WEAPON_PlayerHasWeapon__FP6PLAYERUi(PLAYER *player, unsigned int id);
extern GadgetDef *GADGET_GetDataDef__FUi(unsigned int id);
extern int PowerupShared_Spawn__FUiUiPC7MATRIX4(unsigned int a, unsigned int b, const void *m);
extern unsigned char CrateAmmo_GetNeededAmmo__FP4MobyP6PLAYERPUcUc(Moby *a, PLAYER *b, unsigned char *x, unsigned char n);
extern void *memset(void *p, int c, unsigned int n);

int CrateAmmo_CreateMostNeededAmmo__FP4MobyPUcP6PLAYER(Moby *a, unsigned char *out, PLAYER *b)
{
    Pick *p;
    GadgetDef *w;
    Hist x;
    Hist t;
    unsigned char i;
    unsigned char id;
    int r;

    p = a->pick_54;
    if (p->b_12 == 0x11 || (p->b_12 != 0 && WEAPON_PlayerHasWeapon__FP6PLAYERUi(b, p->b_12))) {
        w = GADGET_GetDataDef__FUi(p->b_12);
        r = PowerupShared_Spawn__FUiUiPC7MATRIX4(0x23823240, w->f_48, a);
        if (r != 0) {
            *out = p->b_12;
            return r;
        }
    }
    memset(&t, 0, sizeof(t));
    t.b[0] = p->b_10;
    t.b[1] = p->b_11;
    t.b[2] = 0x11;
    x = t;
    for (i = 0; i < 8; i++) {
        id = CrateAmmo_GetNeededAmmo__FP4MobyP6PLAYERPUcUc(a, b, x.b, i + 3);
        w = GADGET_GetDataDef__FUi(id);
        r = PowerupShared_Spawn__FUiUiPC7MATRIX4(0x23823240, w->f_48, a);
        if (r != 0) {
            *out = id;
            return r;
        }
        x.b[i + 2] = id;
    }
    *out = 0;
    return 0;
}
