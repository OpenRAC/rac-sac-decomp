/* GCSMEGAROCK_Reset__Fv -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the troupe, its animation table, and each fragment record in the block.
 */

typedef struct GCSFRAG_Troupe GCSFRAG_Troupe;

extern char D_L24_003A4A78[];
extern void ACTOR_ClearTroupe__FP12ACTOR_Troupe(void *troupe);
extern void LWANIM_TableReset__FP12LWANIM_Table(void *table);
extern void GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(GCSFRAG_Troupe *troupe);

void GCSMEGAROCK_Reset__Fv(void)
{
    char *base;
    char *p;
    char *end;

    base = D_L24_003A4A78;
    ACTOR_ClearTroupe__FP12ACTOR_Troupe(base);
    LWANIM_TableReset__FP12LWANIM_Table(base + 0x3C);
    end = base + 0x524;
    p = base + 0x44;
    do {
        GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe((GCSFRAG_Troupe *)p);
        p += 0x68;
    } while (p < end);
}
