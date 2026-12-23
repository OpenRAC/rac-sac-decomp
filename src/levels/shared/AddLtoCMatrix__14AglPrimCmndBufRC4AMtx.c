/* AddLtoCMatrix__14AglPrimCmndBufRC4AMtx -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues a local-to-camera matrix and remembers it, unless it equals the one
 * queued last.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

struct AMtx {
    u128 row[4];
};

struct AglPrimCmndBuf {
    char *start;                /* 0x00 */
    char *end;                  /* 0x04 */
    char pad_08[8];
    char *data;                 /* 0x10 */
    char pad_14[0x2C];
    struct AMtx localMatrix;    /* 0x40 */
    int localSpace;             /* 0x80, 0 to world, 1 to camera */
};

extern void AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(struct AglPrimCmndBuf *self, int command,
                                                                      unsigned char tag, unsigned int word0,
                                                                      unsigned int word1);
extern int IsEqual__C4AMtxRC4AMtxf(const struct AMtx *self, const struct AMtx *other, float epsilon);
extern char *ApeAlign__H1ZPc_X01Ui_X01(char *addr, unsigned int align);
extern void *memcpy(void *destination, const void *source, unsigned int bytes);

static __inline__ char *AllocData(struct AglPrimCmndBuf *self, unsigned int size, unsigned int align)
{
    char *data = self->data;

    if (self->end < data + size + align - 1)
        data = self->start;
    data = ApeAlign__H1ZPc_X01Ui_X01(data, align);
    self->data = data;
    return data;
}

static __inline__ void AddData(struct AglPrimCmndBuf *self, const void *source, unsigned int size,
                               unsigned int align)
{
    memcpy(AllocData(self, size, align), source, size);
    self->data += size;
}

static __inline__ void SetRows(struct AMtx *out, u128 row0, u128 row1, u128 row2, u128 row3)
{
    out->row[0] = row0;
    out->row[1] = row1;
    out->row[2] = row2;
    out->row[3] = row3;
}

static __inline__ void CopyMatrix(struct AMtx *out, const struct AMtx *in)
{
    SetRows(out, in->row[0], in->row[1], in->row[2], in->row[3]);
}

void AddLtoCMatrix__14AglPrimCmndBufRC4AMtx(struct AglPrimCmndBuf *self, const struct AMtx *matrix)
{
    if (self->localSpace != 1 || !IsEqual__C4AMtxRC4AMtxf(&self->localMatrix, matrix, 0.00001f)) {
        CopyMatrix(&self->localMatrix, matrix);
        self->localSpace = 1;
        AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(self, 3, 0, 0, 0);
        AddData(self, matrix, sizeof(struct AMtx), 16);
    }
}
