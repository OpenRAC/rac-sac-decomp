/* Alloc__11ApeMemStackUi -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bump-allocates a block from a memory stack: the block is preceded by a
 * size header, and the stack falls back to the general allocator when the
 * request would overflow the stack's limit.
 */

struct ApeMemStack {
    char pad_00[4];
    void *limit;                 /* +0x04 */
    unsigned char *cur;          /* +0x08 */
};

extern void Initialize__9ApeMemMgrv(void);
extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);
extern unsigned char *ApeAlign__H1ZPv_X01Ui_X01(void *value, unsigned int alignment);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);

void *Alloc__11ApeMemStackUi(struct ApeMemStack *self, unsigned int size)
{
    unsigned int total;
    unsigned int header;
    unsigned char *cur;
    unsigned char *end;

    Initialize__9ApeMemMgrv();
    total = ApeAlign__H1ZUi_X01Ui_X01(size, 0x10);
    header = ApeAlign__H1ZUi_X01Ui_X01(4, 0x10);
    cur = self->cur;
    total += header;
    end = ApeAlign__H1ZPv_X01Ui_X01(cur + total, 0x10);
    if ((unsigned char *)self->limit < end) {
        return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10);
    }
    self->cur = end;
    *(unsigned int *)cur = total - ApeAlign__H1ZUi_X01Ui_X01(4, 0x10);
    return cur + ApeAlign__H1ZUi_X01Ui_X01(4, 0x10);
}
