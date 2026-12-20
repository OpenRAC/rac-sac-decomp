/* LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the file and info pointers, allocates one link node per slot (count
 * plus one), links every node to itself, then runs the two setup calls.
 *
 * Adapted from rac5-sm-decomp src/levels/08_dayni_moon/CORE/Lightweight/LW_Anim/LEVEL_08_20FAB0.c.
 */

struct LWANIM_Link {
    struct LWANIM_Link *next;
    struct LWANIM_Link *prev;
};

typedef struct LWANIM_State {
    const void *file_00;                      /* 0x00 */
    const void *info_04;                      /* 0x04 */
    struct LWANIM_Link *nodes_08;             /* 0x08 */
    int count_0C;                             /* 0x0C */
    int active_10;                            /* 0x10 */
} LWANIM_State;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void func_L10_119FB0(LWANIM_State *self);
extern void LWANIM_StateReset__FP12LWANIM_State(LWANIM_State *self);

void LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(LWANIM_State *self, const void *file, const void *info, int count)
{
    struct LWANIM_Link *p;
    struct LWANIM_Link *end;

    count++;
    self->file_00 = file;
    self->info_04 = info;
    self->count_0C = count;
    self->nodes_08 = _Alloc__6ApeMemUi10ApeMemPooli(count * 8, 0, 16);

    p = self->nodes_08;
    end = p + self->count_0C;
    while (p != end) {
        p->prev = p;
        p->next = p;
        p++;
    }

    func_L10_119FB0(self);
    LWANIM_StateReset__FP12LWANIM_State(self);
}
