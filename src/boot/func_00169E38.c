/* func_00169E38 -- 72 bytes.
 *
 * A function of the boot executable at 0x00169E38; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores four callbacks in the object. When one of them is missing, all four
 * are cleared. Returns 0.
 */

typedef struct Object {
    char pad_000[0x19C];
    void *open;                 /* 0x19C */
    void *close;                /* 0x1A0 */
    void *read;                 /* 0x1A4 */
    void *seek;                 /* 0x1A8 */
} Object;

int func_00169E38(Object *self, void *open, void *close, void *read, void *seek)
{
    if (!open || !close || !read || !seek) {
        open = 0;
        close = 0;
        read = 0;
        seek = 0;
    }
    self->open = open;
    self->close = close;
    self->read = read;
    self->seek = seek;
    return 0;
}
