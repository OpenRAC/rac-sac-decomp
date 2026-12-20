/* PeekCommand__14AglPrimCmndBuf -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the next command byte, wrapping to the buffer start when too little room remains.
 */

struct AglPrimCmndBuf {
    char *start;    /* 0x00 */
    char *end;      /* 0x04 */
    char pad_08[4];
    char *cur;      /* 0x0C */
};

extern unsigned char *ApeAlign__H1ZPc_X01Ui_X01(char *addr, unsigned int align);

unsigned char PeekCommand__14AglPrimCmndBuf(struct AglPrimCmndBuf *self)
{
    char *p = self->cur;

    if (self->end < p + 11)
        p = self->start;
    return *ApeAlign__H1ZPc_X01Ui_X01(p, 4);
}
