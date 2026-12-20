/* GetLtoCMatrix__14AglPrimCmndBuf -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a command record, then reserves a 16-byte-aligned 64-byte matrix in
 * the ring buffer (wrapping to the start when needed) and returns it.
 */

typedef struct AglPrimCmndBuf {
    char *base;         /* 0x00 */
    char *end;          /* 0x04 */
    char pad_08[4];
    char *cur;          /* 0x0C */
} AglPrimCmndBuf;

extern char *ApeAlign__H1ZPc_X01Ui_X01(char *addr, unsigned int align);
extern char *GetCommand__14AglPrimCmndBuf(AglPrimCmndBuf *self);

char *GetLtoCMatrix__14AglPrimCmndBuf(AglPrimCmndBuf *self)
{
    char *p;

    GetCommand__14AglPrimCmndBuf(self);
    p = self->cur;
    if (self->end < p + 0x4F)
        p = self->base;
    p = ApeAlign__H1ZPc_X01Ui_X01(p, 16);
    self->cur = p + 0x40;
    return p;
}
