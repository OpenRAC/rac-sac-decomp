/* Arena_GetMobyBolts__FPC4Moby -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the bolts that one enemy of an arena challenge gives, or 0 without gadget
 * 0x1B: an even share of what is left for the enemies of its kind. The share is taken
 * from what is left. The names of the static tables are ours; the compiler orders some
 * address loads by name.
 */

typedef struct ArenaEnemyKind {
    unsigned int typeSig;           /* 0x00 */
    unsigned int formSig;           /* 0x04 */
    int xp;                         /* 0x08 share of one enemy of this kind */
} ArenaEnemyKind;

typedef struct SpawnForm {
    unsigned char pad_00[0x20];
    unsigned int formSig;           /* 0x20 */
    unsigned char pad_24[0x10];
} SpawnForm;

typedef struct EnemyInfo {
    unsigned int field_00;
    SpawnForm *forms;               /* 0x04 */
    unsigned int pad_08[10];
    unsigned int typeSig;           /* 0x30 */
} EnemyInfo;

typedef struct Moby {
    unsigned char pad_00[0x40];
    EnemyInfo *info;                /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char state;            /* 0x45 */
    unsigned char pad_46[0x1E];
    unsigned int flag_64 : 1;       /* 0x64 */
    unsigned int counted : 2;       /* the arena counts the death of this enemy */
    unsigned int flags_64 : 29;
} Moby;

extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern const ArenaEnemyKind enemyTypes_L01_2944D8[19];

/* Per kind: enemies that the challenge sends, enemies already paid for, bolts still to give. */
extern unsigned int enemyTotals_L01_254B30[19];

extern unsigned int killTotals_L01_254BE0[19];
extern int boltsLeft_L01_254D40[19];

int Arena_GetMobyBolts__FPC4Moby(const Moby *moby)
{
    int bolts = 0;

    if (GADGET_PlayerHasGadget__FUi(0x1B)) {
        EnemyInfo *info = moby->info;
        unsigned int typeSig = info->typeSig;
        unsigned int formSig = info->forms[moby->form].formSig;
        int kind = -1;
        unsigned int i;

        for (i = 0; i < 19; i++) {
            if (enemyTypes_L01_2944D8[i].typeSig == typeSig && enemyTypes_L01_2944D8[i].formSig == formSig) {
                kind = i;
                break;
            }
        }
        if ((int)enemyTotals_L01_254B30[kind] - (int)killTotals_L01_254BE0[kind] <= 0) {
            enemyTotals_L01_254B30[kind] = killTotals_L01_254BE0[kind] + 1;
        }
        bolts = (int)((float)boltsLeft_L01_254D40[kind] /
                   (float)(enemyTotals_L01_254B30[kind] - killTotals_L01_254BE0[kind]) + 0.5f);
        boltsLeft_L01_254D40[kind] -= bolts;
        if (boltsLeft_L01_254D40[kind] < 0) {
            boltsLeft_L01_254D40[kind] = 0;
        }
    }
    return bolts;
}
