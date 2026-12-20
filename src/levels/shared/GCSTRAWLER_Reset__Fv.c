/* GCSTRAWLER_Reset__Fv -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the strawler troupe, resets its animation table, and then resets
 * each fragment record in the strided fragment array.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_106880.c.
 */

extern char D_L24_003A5040[];
extern void ACTOR_ClearTroupe__FP12ACTOR_Troupe(char *troupe);
extern void LWANIM_TableReset__FP12LWANIM_Table(char *table);
extern void GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(char *frag);

void GCSTRAWLER_Reset__Fv(void)
{
    char *base;
    char *p;
    char *end;

    base = D_L24_003A5040;
    ACTOR_ClearTroupe__FP12ACTOR_Troupe(base);
    end = base + 0x384;
    LWANIM_TableReset__FP12LWANIM_Table(base + 0x3C);
    p = base + 0x44;
    do {
        GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(p);
        p += 0x68;
    } while (p < end);
}
