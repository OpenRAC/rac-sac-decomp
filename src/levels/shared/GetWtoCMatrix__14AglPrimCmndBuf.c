/* GetWtoCMatrix__14AglPrimCmndBuf -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the next command, then takes a 16-byte aligned 64-byte matrix from
 * the read pointer, wrapping to the buffer start when it would overrun.
 */

struct AglPrimCmndBuf {
    char *start;            /* 0x00 */
    char *end;              /* 0x04 */
    char pad_08[4];         /* 0x08 */
    char *read;             /* 0x0C */
};

extern void GetCommand__14AglPrimCmndBuf(struct AglPrimCmndBuf *self);
extern char *ApeAlign__H1ZPc_X01Ui_X01(char *addr, unsigned int align);

char *GetWtoCMatrix__14AglPrimCmndBuf(struct AglPrimCmndBuf *self)
{
    char *p;

    GetCommand__14AglPrimCmndBuf(self);
    p = self->read;
    if (self->end < p + 0x40 + 0x10 - 1)
        p = self->start;
    p = ApeAlign__H1ZPc_X01Ui_X01(p, 0x10);
    self->read = p + 0x40;
    return p;
}
