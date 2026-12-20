/* AddTexture__14AglPrimCmndBufP10AglTexture -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the texture changes, records it as current, invalidates the current
 * material and appends a texture command carrying the texture pointer.
 */

struct AglMaterial;
struct AglTexture;

struct AglPrimCmndBuf {
    char *base;                 /* 0x00 */
    char *end;                  /* 0x04 */
    char pad_08[0x8];
    char *cur;                  /* 0x10 */
    char pad_14[0x1C];
    struct AglMaterial *material; /* 0x30 */
    struct AglTexture *texture;  /* 0x34 */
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

void AddTexture__14AglPrimCmndBufP10AglTexture(struct AglPrimCmndBuf *self, struct AglTexture *texture)
{
    if (texture != self->texture) {
        self->texture = texture;
        self->material = (struct AglMaterial *)-1;
        AddCommand__14AglPrimCmndBufQ214AglPrimCmndBuf4CMNDUcUiUi(self, 6, 0, 0, 0);
        AddData(self, &texture, sizeof(texture), 4);
    }
}
