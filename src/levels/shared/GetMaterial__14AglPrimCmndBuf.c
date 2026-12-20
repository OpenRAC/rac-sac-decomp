/* GetMaterial__14AglPrimCmndBuf -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the next word-aligned material pointer from the command buffer,
 * wrapping to the start when it would not fit.
 */

struct AglPrimCmndBuf {
    char *base;     /* 0x00 */
    char *end;      /* 0x04 */
    char pad_08[4];
    char *cur;      /* 0x0C */
};

extern void GetCommand__14AglPrimCmndBuf(struct AglPrimCmndBuf *self);
extern char *ApeAlign__H1ZPc_X01Ui_X01(char *addr, unsigned int align);

void *GetMaterial__14AglPrimCmndBuf(struct AglPrimCmndBuf *self)
{
    char *p;

    GetCommand__14AglPrimCmndBuf(self);
    p = self->cur;
    if (self->end < p + 0x4 + 0x3) {
        p = self->base;
    }
    p = ApeAlign__H1ZPc_X01Ui_X01(p, 0x4);
    self->cur = p + 0x4;
    return *(void **)p;
}
