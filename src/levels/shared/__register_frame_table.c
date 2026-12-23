/* __register_frame_table -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers a table of exception frame information, with a newly allocated
 * record.
 */

struct object {
    void *pc_begin;          /* 0x00 */
    void *pc_end;            /* 0x04 */
    void *fde_begin;         /* 0x08 */
    void *fde_array;         /* 0x0C */
    unsigned int count;      /* 0x10 */
    struct object *next;     /* 0x14 */
};

extern void *malloc(unsigned int size);
extern void __register_frame_info_table(void *begin, struct object *record);

void __register_frame_table(void *begin)
{
    struct object *record = (struct object *)malloc(sizeof(struct object));

    __register_frame_info_table(begin, record);
}
