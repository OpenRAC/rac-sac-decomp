/* __deregister_frame_info -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1ED6F8.c (commit 3470a58cb).
 */

/* __deregister_frame_info -- unlinks and returns the registered frame-info record starting at the given address. */
typedef struct frame_info {
    void *buffer_owner;
    int pad4;
    void *begin;
    void *buffer;
    int pad10;
    struct frame_info *next;
} frame_info;

extern frame_info *D_FE_002564B8;
extern void free(void *p);
extern void abort(void) __attribute__((noreturn));

void *__deregister_frame_info(void *begin) {
    frame_info **p;
    frame_info *ob;

    for (p = &D_FE_002564B8; *p != 0; p = &(*p)->next) {
        ob = *p;
        if (ob->begin == begin) {
            *p = ob->next;
            if (ob->buffer_owner != 0) {
                free(ob->buffer);
            }
            return ob;
        }
    }
    abort();
}
