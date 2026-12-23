/* BREAKABLE_Reset__Fv -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Restores every breakable of the level: shows its tie again, resets its
 * moby and clears the shrapnel.
 */

typedef struct ApeObj ApeObj;

typedef struct Tie {
    char pad_00[0x48];
    ApeObj *object;         /* 0x48 */
    char pad_4C[0x16];
    unsigned char extraCount; /* 0x62 */
    unsigned char hiddenMask; /* 0x63 */
} Tie;

typedef struct TieGroup {
    char pad_00[0x10];
    Tie *ties;              /* 0x10 */
    int count;              /* 0x14 */
} TieGroup;

typedef struct UberBOG {
    char pad_00[0x24];
    TieGroup *tieGroups;    /* 0x24 */
} UberBOG;

typedef struct MobyType {
    char pad_00[0x54];
} MobyType;

typedef struct BreakableMoby {
    char pad_00[0x40];
    MobyType *type;         /* 0x40 */
    unsigned char form;     /* 0x44 */
    unsigned char mode;     /* 0x45 */
    char pad_46[0x02];
} BreakableMoby;

typedef struct BreakableDef {
    char pad_00[0x08];
    int hiddenPart;         /* 0x08 */
    char pad_0C[0x08];
} BreakableDef;

typedef struct LWSHRAPNEL_Troupe {
    int unk_00;
} LWSHRAPNEL_Troupe;

typedef struct BreakableManager {
    BreakableDef *defs;     /* 0x000 */
    int count;              /* 0x004 */
    unsigned char groups[0x100]; /* 0x008 */
    BreakableMoby *mobys;   /* 0x108 */
    int unk_10C;
    int unk_110;
    int unk_114;            /* 0x114 */
    int unk_118;
    LWSHRAPNEL_Troupe troupe; /* 0x11C */
} BreakableManager;

extern unsigned char D_L01_00253FCC;
extern MobyType D_L01_00253FD8;
extern UberBOG *G_UberBOG;
extern BreakableManager g_breakable;
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);
extern void BREAKABLE_TurnTieCollisionIntoBreakable__FP3TieP4Moby(Tie *tie, BreakableMoby *moby);
extern void LWSHRAPNEL_ResetTroupe__FP17LWSHRAPNEL_Troupe(LWSHRAPNEL_Troupe *troupe);

void BREAKABLE_Reset__Fv(void)
{
    TieGroup *groups;
    BreakableMoby *moby;
    int count;
    int i;

    D_L01_00253FCC = 1;
    groups = G_UberBOG->tieGroups;
    count = g_breakable.count;
    moby = g_breakable.mobys;
    for (i = 0; i < count; i++) {
        BreakableDef *def = &g_breakable.defs[i];
        TieGroup *group = &groups[g_breakable.groups[i]];
        Tie *tie = group->ties;
        int tieCount = group->count;
        int j;

        for (j = 0; j < tieCount; j++) {
            if (tie->object != 0) {
                SetVisible__6ApeObjbT1(tie->object, 1, 0);
            }
            moby->type = &D_L01_00253FD8;
            moby->mode = 0;
            if (def->hiddenPart >= 0) {
                tie->hiddenMask = ~(1 << def->hiddenPart);
            }
            BREAKABLE_TurnTieCollisionIntoBreakable__FP3TieP4Moby(tie, moby);
            moby++;
            tie = (Tie *)((char *)tie + sizeof(Tie) + tie->extraCount * 8);
        }
    }
    LWSHRAPNEL_ResetTroupe__FP17LWSHRAPNEL_Troupe(&g_breakable.troupe);
    g_breakable.unk_114 = 0;
}
