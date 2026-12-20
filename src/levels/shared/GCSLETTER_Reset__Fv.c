/* GCSLETTER_Reset__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the letter troupe, then resets every fragment troupe element
 * in the pool.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_101AC8.c.
 */

struct Elem {
    unsigned char pad0[0x68];
};

struct Pool {
    unsigned char pad0[0x18];
    struct Elem *begin;
    int count;
};

extern unsigned char D_L24_003A4830[];

void ACTOR_ClearTroupe__FP12ACTOR_Troupe(void *a0);
void GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(struct Elem *e);

void GCSLETTER_Reset__Fv(void)
{
    struct Pool *p;
    struct Elem *cur;
    struct Elem *end;

    ACTOR_ClearTroupe__FP12ACTOR_Troupe(D_L24_003A4830);
    p = (struct Pool *)(D_L24_003A4830 + 0x1C);
    cur = p->begin;
    end = (struct Elem *)((unsigned char *)cur + p->count * 0x68);
    while (cur != end) {
        GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(cur);
        cur++;
    }
}
