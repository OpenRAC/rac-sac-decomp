/* __register_frame_info -- 40 bytes. FE.REL 0x0D78E0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x14; 4 of 10 words differ.
 * Retail emits the stores to the two bound fields and the array pointer
 * first and the count clear last. The attempt hoists the count clear ahead
 * of them regardless of source order, so the stores appear in a different
 * sequence. This is store scheduling, apparently not controllable from
 * source order or field types.
 *
 * Exception-frame registration routine from the unwind runtime. It
 * initialises a frame object with the given frame-description pointer,
 * zeroed bounds and array and count, and pushes it onto the global list of
 * registered objects.
 *
 * Reopen only when the original runtime source revision or a matched
 * sibling unwind function with the same store run is available to show the
 * exact statement form. Declaring the count differently is not a lever
 * here, since the count store stayed hoisted whatever the source order or
 * field types.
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

void __register_frame_info(void *begin, struct object *ob)
{
    ob->fde_begin = begin;
    ob->next = D_FE_002564B8;
    D_FE_002564B8 = ob;
    ob->pc_begin = ob->pc_end = 0;
    ob->fde_array = 0;
    ob->count = 0;
}
