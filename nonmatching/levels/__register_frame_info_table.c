/* __register_frame_info_table -- 40 bytes. FE.REL 0x0D7938 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x10; 5 of 10 words differ.
 * Two scheduling differences: retail stores the new list head before the
 * begin field while the attempt does the reverse, and the count clear is
 * hoisted ahead of the bound stores in the attempt whereas retail clears it
 * last. The mismatch class is store scheduling.
 *
 * Variant of the exception-frame registration routine that also records the
 * frame-description table pointer as the object's array. It links the
 * object onto the global list of registered objects.
 *
 * Reopen when the sibling registration routine is matched, so its statement
 * order can be reused here, or with the list-head update moved ahead of the
 * field initialisations in the source.
 */
struct dwarf_fde;

struct object {
    void *pc_begin;            /* 0x00 */
    void *pc_end;              /* 0x04 */
    struct dwarf_fde *fde_begin;         /* 0x08 */
    struct dwarf_fde **fde_array;        /* 0x0C */
    unsigned int count;         /* 0x10 */
    struct object *next;       /* 0x14 */
};

extern struct object *D_FE_002564B8;

void __register_frame_info_table(void *begin, struct object *ob)
{
    ob->fde_begin = begin;
    ob->fde_array = begin;
    ob->next = D_FE_002564B8;
    D_FE_002564B8 = ob;
    ob->pc_begin = ob->pc_end = 0;
    ob->count = 0;
}
