/* __15AglRenderListUIPCc -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a render list with a name: the base render list fields are
 * initialized, two empty entry records are cleared, and the derived vtable
 * is installed. Returns the object.
 */

struct AglRenderListUI {
    unsigned int field_00;          /* 0x00 */
    unsigned int field_04;          /* 0x04 */
    int flags_08;                   /* 0x08 */
    const char *name;               /* 0x0C */
    unsigned int entries[6];        /* 0x10 (two 12-byte records) */
    unsigned int count_28;          /* 0x28 */
    unsigned int count_2C;          /* 0x2C */
    unsigned int count_30;          /* 0x30 */
    void *vtable;                   /* 0x34 */
};

extern unsigned char _vt$14AglIRenderList[];
extern unsigned char _vt$15AglRenderListUI[];

struct AglRenderListUI *__15AglRenderListUIPCc(struct AglRenderListUI *self, const char *name)
{
    unsigned int *entry;
    int i;

    self->name = name;
    self->vtable = _vt$14AglIRenderList;
    self->flags_08 = self->flags_08 & -2;
    self->field_00 = 0;
    self->field_04 = 0;
    entry = self->entries;
    for (i = 1; i != -1; i--) {
        entry[0] = 0;
        entry[1] = 0;
        entry[2] = 0;
        entry += 3;
    }
    self->count_28 = 0;
    self->vtable = _vt$15AglRenderListUI;
    self->count_2C = 0;
    self->count_30 = 0;
    return self;
}
