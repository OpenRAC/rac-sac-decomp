/* __register_frame_info_table -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records an array of exception tables in the list of the unwinder.
 * From the GCC runtime library (libgcc, frame.c); see THIRD_PARTY_NOTICES.md.
 */

struct object {
    void *pc_begin;                         /* 0x00 */
    void *pc_end;                           /* 0x04 */
    void *fde_begin;                        /* 0x08 */
    void *fde_array;                        /* 0x0C */
    unsigned int count;                     /* 0x10 */
    struct object *next;                    /* 0x14 */
};

extern struct object *D_FE_002564B8;

void __register_frame_info_table(void *begin, struct object *ob)
{
    ob->fde_begin = begin;
    ob->fde_array = begin;

    ob->pc_begin = ob->pc_end = 0;
    ob->count = 0;

    ob->next = D_FE_002564B8;
    D_FE_002564B8 = ob;
}
