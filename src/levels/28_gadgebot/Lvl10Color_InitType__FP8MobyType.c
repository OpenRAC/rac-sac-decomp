/* Lvl10Color_InitType__FP8MobyType -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the tie type that the colour changer tints.
 */

typedef struct TieType {
    unsigned int id;                /* 0x00 */
    char pad_04[0x14];
} TieType;

typedef struct TieTypePointer {
    TieType *p;                     /* 0x00 */
} TieTypePointer;

typedef struct UberBog {
    char pad_00[0x24];
    TieType *tieTypes;              /* 0x24 */
    unsigned int numTieTypes;       /* 0x28 */
} UberBog;

typedef struct UberBogPointer {
    UberBog *p;                     /* 0x00 */
} UberBogPointer;

extern UberBogPointer G_UberBOG;
extern TieTypePointer D_L28_00205194;

void Lvl10Color_InitType__FP8MobyType(void *type)
{
    unsigned int i;

    for (i = 0; i < G_UberBOG.p->numTieTypes; i++) {
        TieType *tieType = &G_UberBOG.p->tieTypes[i];

        if (tieType->id == 0xF2F124A0) {
            D_L28_00205194.p = tieType;
            break;
        }
    }
}
