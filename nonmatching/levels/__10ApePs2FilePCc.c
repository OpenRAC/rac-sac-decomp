/* __10ApePs2FilePCc -- 84 bytes. FE.REL 0x0EAE88 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x16; 8 of 21 words differ.
 * Store order matches, but the compiler assigns the vtable address, the
 * tail block pointer and the minus-one value to different registers than
 * retail, which changes the base register of the last three stores.
 * Register allocation class.
 *
 * Constructor for the PS2 file object. It runs the base constructor with
 * the name, installs the vtable, clears the descriptor and size slots,
 * clears the buffer pointer in the trailing block and writes minus-one
 * sentinels into two of its fields.
 *
 * Reopen by reaching the trailing fields directly from the object rather
 * than through a local pointer to the tail block, or by reordering the
 * sentinel stores, to change which value gets which register.
 */
struct ApePs2FileTail { void *buffer00; int field04; int field08; int field0C; };
struct ApePs2File { char pad_00[0x110]; void *vtable110; char pad_114[0x4]; int fd118; int field11C; char pad_120[0x4]; struct ApePs2FileTail tail; };
extern char _vt$10ApePs2File[];
extern void __7ApeFilePCc(struct ApePs2File *self, const char *name);
struct ApePs2File *__10ApePs2FilePCc(struct ApePs2File *self, const char *name)
{
    struct ApePs2FileTail *t;
    __7ApeFilePCc(self, name);
    self->vtable110 = _vt$10ApePs2File;
    self->fd118 = 0;
    self->field11C = 0;
    t = &self->tail;
    t->buffer00 = 0;
    t->field08 = -1;
    t->field0C = -1;
    t->field04 = 0;
    return self;
}
