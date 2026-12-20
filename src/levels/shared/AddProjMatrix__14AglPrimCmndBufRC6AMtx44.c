/* AddProjMatrix__14AglPrimCmndBufRC6AMtx44 -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a projection-matrix command followed by a 16-byte aligned copy of
 * the 4x4 matrix to the command buffer.
 */

typedef struct {
    float m[4][4];
} AMtx44;

struct AglPrimCmndBuf {
    char *base;                 /* 0x00 */
    char *end;                  /* 0x04 */
    char pad_08[0x8];
    char *cur;                  /* 0x10 */
    char pad_14[0x24];
};

extern void AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(struct AglPrimCmndBuf *self, int cmnd,
                                                                      unsigned char flags, unsigned int a,
                                                                      unsigned int b);
extern char *ApeAlign__H1ZPc_X01Ui_X01(char *addr, unsigned int align);
extern void *memcpy(void *destination, const void *source, unsigned int bytes);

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

void AddProjMatrix__14AglPrimCmndBufRC6AMtx44(struct AglPrimCmndBuf *self, const AMtx44 *mtx)
{
    AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(self, 0, 0, 0, 0);
    AddData(self, mtx, sizeof(*mtx), 0x10);
}
