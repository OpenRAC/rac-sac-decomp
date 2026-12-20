/* AddWtoCMatrix__14AglPrimCmndBufRC4AMtx -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues a world-to-camera matrix command and copies the matrix into the
 * buffer's aligned data area, wrapping to the start when it would overflow.
 */

struct AMtx {
    float m[4][4];
};

struct AglPrimCmndBuf {
    char *start;                /* 0x00 */
    char *end;                  /* 0x04 */
    char pad_08[8];
    char *data;                 /* 0x10 */
};

extern void AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(
    struct AglPrimCmndBuf *self, int command, unsigned char tag,
    unsigned int word0, unsigned int word1);
extern char *ApeAlign__H1ZPc_X01Ui_X01(char *addr, unsigned int align);
extern void *memcpy(void *destination, const void *source, int bytes);

static __inline__ char *AllocData(struct AglPrimCmndBuf *self, unsigned int size,
                                  unsigned int align)
{
    char *data = self->data;

    if (self->end < data + size + align - 1)
        data = self->start;
    data = ApeAlign__H1ZPc_X01Ui_X01(data, align);
    self->data = data;
    return data;
}

void AddWtoCMatrix__14AglPrimCmndBufRC4AMtx(struct AglPrimCmndBuf *self,
                                            const struct AMtx *matrix)
{
    AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(self, 1, 0, 0, 0);
    memcpy(AllocData(self, sizeof(struct AMtx), 16), matrix, sizeof(struct AMtx));
    self->data += sizeof(struct AMtx);
}
