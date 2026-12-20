/* GCSMINI_Reset__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the GCS mini troupe, then resets each strided fragment record of
 * its fragment table.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_101AC8.c.
 */

struct GCSMINI_FragTable {
    char pad_00[0x18];
    char *frags;            /* 0x18 relative to this table (0x34 in troupe) */
    int count;              /* 0x1C relative to this table (0x38 in troupe) */
};

extern char D_L24_003A4FC0[];

extern void ACTOR_ClearTroupe__FP12ACTOR_Troupe(char *);
extern void GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(char *);

void GCSMINI_Reset__Fv(void)
{
    char *troupe;
    struct GCSMINI_FragTable *tbl;
    char *p;
    char *end;

    troupe = D_L24_003A4FC0;
    ACTOR_ClearTroupe__FP12ACTOR_Troupe(troupe);
    tbl = (struct GCSMINI_FragTable *)(troupe + 0x1C);
    p = tbl->frags;
    end = p + tbl->count * 0x68;
    while (p != end) {
        GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(p);
        p += 0x68;
    }
}
