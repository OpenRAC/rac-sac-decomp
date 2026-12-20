/* GCSMAXI_Reset__Fv -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the GCS maxi troupe: clears the troupe, resets its LWANIM table,
 * then resets each strided fragment record up to the end of the table.
 */

extern void ACTOR_ClearTroupe__FP12ACTOR_Troupe(char *);
extern void LWANIM_TableReset__FP12LWANIM_Table(char *);
extern void GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(char *);
extern char D_L24_003A4870[];

void GCSMAXI_Reset__Fv(void)
{
    char *troupe;
    char *p;
    char *end;

    troupe = D_L24_003A4870;
    ACTOR_ClearTroupe__FP12ACTOR_Troupe(troupe);
    end = troupe + 0x1E4;
    p = troupe + 0x44;
    LWANIM_TableReset__FP12LWANIM_Table(troupe + 0x3C);
    do {
        GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(p);
        p += 0x68;
    } while (p < end);
}
