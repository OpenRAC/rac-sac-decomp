/* CrateShared_TroupePostReset__FP18CrateShared_Troupe -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finishes the reset of a crate troupe and makes the render object of each of
 * its crates visible again.
 */

struct ApeObj;

typedef struct Moby {
    char pad_00[0x7C];
    struct ApeObj *object;      /* 0x7C */
} Moby;

typedef struct CrateMobys {
    char pad_00[0xC];
    Moby *mobys;                /* 0x0C */
    char pad_10[0x2C];
    int count;                  /* 0x3C */
} CrateMobys;

typedef struct CrateShared_Troupe {
    char pad_00[4];
    CrateMobys *list;           /* 0x04 */
} CrateShared_Troupe;

typedef struct CrateShared {
    unsigned char registered;   /* 0x00 */
    int smokeOuterSystem;       /* 0x04 */
    int smokeCenterSystem;      /* 0x08 */
    struct CrateShared_Troupe *troupes; /* 0x0C */
    unsigned char field_10;     /* 0x10 */
    unsigned char field_11;     /* 0x11 */
} CrateShared;

extern CrateShared g_crateShared;

extern void func_L01_1193E0(void);
extern void func_L01_119428(CrateShared_Troupe *troupe);
extern void SetVisible__6ApeObjbT1(struct ApeObj *self, int visible, int recurse);

void CrateShared_TroupePostReset__FP18CrateShared_Troupe(CrateShared_Troupe *troupe)
{
    Moby *moby;
    Moby *end;

    if (g_crateShared.field_10) {
        func_L01_1193E0();
        g_crateShared.field_10 = 0;
    }
    func_L01_119428(troupe);
    g_crateShared.field_11 = 1;
    moby = troupe->list->mobys;
    end = moby + troupe->list->count;
    for (; moby != end; moby++) {
        if (moby->object != 0) {
            SetVisible__6ApeObjbT1(moby->object, 1, 0);
        }
    }
}
