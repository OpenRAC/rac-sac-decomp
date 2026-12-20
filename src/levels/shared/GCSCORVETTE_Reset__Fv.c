/* GCSCORVETTE_Reset__Fv -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the corvette's troupe, its animation table and each fragment
 * troupe record in the trailing array.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_106880.c.
 */

extern void ACTOR_ClearTroupe__FP12ACTOR_Troupe(char *);
extern void LWANIM_TableReset__FP12LWANIM_Table(char *);
extern void GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(char *);

extern char D_L24_003A43B0[];

void GCSCORVETTE_Reset__Fv(void)
{
    char *base;
    char *p;
    char *end;

    base = D_L24_003A43B0;
    ACTOR_ClearTroupe__FP12ACTOR_Troupe(base);
    end = base + 0x3F0;
    LWANIM_TableReset__FP12LWANIM_Table(base + 0x3C);
    p = base + 0x48;
    do {
        GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(p);
        p += 0x68;
    } while (p < end);
}
