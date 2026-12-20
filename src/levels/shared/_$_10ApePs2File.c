/* _$_10ApePs2File -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor: installs the PS2 file vtable, closes the descriptor when one
 * is open, releases the 0x124 buffer, and then runs the base file
 * destructor with the same in-charge argument.
 */

struct ApePs2File {
    char pad_00[0x110];         /* 0x000 */
    void *vtable110;            /* 0x110 */
    char pad_114[0x4];          /* 0x114 */
    int fd118;                  /* 0x118 */
    char pad_11C[0x8];          /* 0x11C */
    void *buffer124;            /* 0x124 */
};

extern char _vt$10ApePs2File[];
extern int Close__10ApePs2File(struct ApePs2File *self);
extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);
extern void _$_7ApeFile(struct ApePs2File *self, int inCharge);

void _$_10ApePs2File(struct ApePs2File *self, int inCharge)
{
    self->vtable110 = _vt$10ApePs2File;
    if (self->fd118 >= 0) {
        Close__10ApePs2File(self);
    }
    if (self->buffer124 != 0) {
        _Free__6ApeMemPv10ApeMemPool(self->buffer124, 1);
        self->buffer124 = 0;
    }
    _$_7ApeFile(self, inCharge);
}
