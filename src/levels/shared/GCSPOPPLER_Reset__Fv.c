/* GCSPOPPLER_Reset__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the popper troupe, then resets every fragment troupe in the pool.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_101AC8.c.
 */

struct GCSFRAG_Troupe;
struct GCSFRAG_Elem;

struct GCSFRAG_Pool {
    unsigned char pad0[0x18];       /* 0x00 */
    struct GCSFRAG_Elem *begin;     /* 0x18 */
    int count;                      /* 0x1C */
};

struct GCSFRAG_Elem {
    unsigned char pad0[0x68];
};

extern unsigned char D_L24_003A5000[];
extern void ACTOR_ClearTroupe__FP12ACTOR_Troupe(void *troupe);
extern void GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(void *troupe);

void GCSPOPPLER_Reset__Fv(void)
{
    struct GCSFRAG_Pool *pool;
    struct GCSFRAG_Elem *cur;
    struct GCSFRAG_Elem *end;

    ACTOR_ClearTroupe__FP12ACTOR_Troupe(D_L24_003A5000);
    pool = (struct GCSFRAG_Pool *)(D_L24_003A5000 + 0x1C);
    cur = pool->begin;
    end = cur + pool->count;
    while (cur != end) {
        GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(cur);
        cur++;
    }
}
