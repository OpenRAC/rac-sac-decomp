/* GetCommand__14AglPrimCmndBuf -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reserves an 8-byte command record in the ring buffer, wrapping to the
 * start when the space left is too small, and returns it.
 */

typedef struct AglPrimCmndBuf {
    char *base;         /* 0x00 */
    char *end;          /* 0x04 */
    char pad_08[4];
    char *cur;          /* 0x0C */
} AglPrimCmndBuf;

extern char *ApeAlign__H1ZPc_X01Ui_X01(char *addr, unsigned int align);

char *GetCommand__14AglPrimCmndBuf(AglPrimCmndBuf *self)
{
    char *p = self->cur;

    if (self->end < p + 11)
        p = self->base;
    p = ApeAlign__H1ZPc_X01Ui_X01(p, 4);
    self->cur = p + 8;
    return p;
}
