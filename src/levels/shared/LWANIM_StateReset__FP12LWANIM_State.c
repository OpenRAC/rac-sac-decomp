/* LWANIM_StateReset__FP12LWANIM_State -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links every pool entry to itself and clears the active count.
 *
 * Adapted from rac5-sm-decomp src/levels/shared/CORE/Lightweight/LW_Anim/LEVEL_08_20FA38.c.
 */

struct LWANIM_Link {
    struct LWANIM_Link *next;
    struct LWANIM_Link *prev;
};

typedef struct LWANIM_State {
    char pad_00[8];
    struct LWANIM_Link *first_08;
    int count_0C;
    int active_10;
} LWANIM_State;

void LWANIM_StateReset__FP12LWANIM_State(LWANIM_State *s)
{
    struct LWANIM_Link *p = s->first_08;
    struct LWANIM_Link *end = p + s->count_0C;

    s->active_10 = 0;
    for (; p != end; p++) {
        p->prev = p;
        p->next = p;
    }
}
