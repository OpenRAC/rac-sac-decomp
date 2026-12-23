/* AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends an 8-byte command record (opcode byte, flags, and two halfwords)
 * to the primitive command buffer, reserving 4-byte aligned space for it.
 *
 * Adapted from rac-sac-decomp src/levels/shared/AddProjMatrix__14AglPrimCmndBufRC6AMtx44.c.
 */
typedef struct {
    unsigned char op;           /* 0x00 */
    unsigned char pad_01;       /* 0x01 */
    unsigned short flags;       /* 0x02 */
    unsigned short a;           /* 0x04 */
    unsigned short b;           /* 0x06 */
} AglCmndRec;

struct AglPrimCmndBuf {
    char *base;                 /* 0x00 */
    char *end;                  /* 0x04 */
    char pad_08[0x8];
    char *cur;                  /* 0x10 */
    char pad_14[0x24];
};

extern char *ApeAlign__H1ZPc_X01Ui_X01(char *addr, unsigned int align);
extern void *memcpy(void *destination, const void *source, unsigned int bytes);
extern void *memset(void *destination, int value, unsigned int bytes);

static inline char *Reserve(struct AglPrimCmndBuf *self, unsigned int size, unsigned int align)
{
    char *p = self->cur;

    if (self->end < p + size + align - 1)
        p = self->base;
    p = ApeAlign__H1ZPc_X01Ui_X01(p, align);
    self->cur = p;
    return p;
}

static inline void AddData(struct AglPrimCmndBuf *self, const void *data, unsigned int size,
                           unsigned int align)
{
    memcpy(Reserve(self, size, align), data, size);
    self->cur += size;
}

void AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(struct AglPrimCmndBuf *self, int cmnd,
                                                              unsigned char flags, unsigned int a,
                                                              unsigned int b)
{
    AglCmndRec cmd;

    memset(&cmd, 0, sizeof(cmd));
    cmd.op = cmnd;
    cmd.flags = flags;
    cmd.a = a;
    cmd.b = b;
    AddData(self, &cmd, sizeof(cmd), 4);
}
