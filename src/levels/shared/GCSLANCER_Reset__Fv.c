/* GCSLANCER_Reset__Fv -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_101AC8.c.
 *
 * Clears the lancer troupe, then resets every fragment in its pool.
 */

typedef struct Frag {
    char pad_00[0x68];
} Frag;

typedef struct Pool {
    char pad_00[0x18];
    Frag *begin_18;      /* absolute offset 0x34 of the troupe */
    int count_1C;        /* absolute offset 0x38 of the troupe */
} Pool;

typedef struct Troupe {
    char pad_00[0x1C];
    Pool pool_1C;
} Troupe;

extern char D_L24_003A47C0[];
extern void ACTOR_ClearTroupe__FP12ACTOR_Troupe(Troupe *t);
extern void GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(Frag *f);

void GCSLANCER_Reset__Fv(void)
{
    Troupe *t = (Troupe *)D_L24_003A47C0;
    Pool *pool;
    Frag *cur;
    Frag *end;

    ACTOR_ClearTroupe__FP12ACTOR_Troupe(t);
    pool = &t->pool_1C;
    cur = pool->begin_18;
    end = cur + pool->count_1C;
    while (cur != end) {
        GCSFRAG_ResetTroupe__FP14GCSFRAG_Troupe(cur);
        cur++;
    }
}
