/* BeginRenderTarget__14AglPrimCmndBuf -- 184 bytes. FE.REL 0x077BF8 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x84; 9 of 46 words differ.
 * The compiler loads the two halfword counts in the opposite order from
 * retail and consequently computes and stores the three range words in a
 * different order, although the source writes them in retail's order. This
 * is an instruction scheduling and register assignment mismatch.
 *
 * Starts a render target in the primitive command buffer: resets the cache,
 * emits the projection and view matrices of the current render target plus
 * the identity local-to-world matrix, clears state bytes, rewrites bits 28
 * to 30 of a control word so they hold the value 2, and recomputes three
 * range words from the buffer base.
 *
 * Reopen with the counts read into locals first or the range stores split
 * differently, or with a union or struct form for the control word, since
 * the retail order suggests the 0x2C count is consumed first.
 */
struct AglPrimCmndBuf {
    char pad_00[0x14];           /* 0x00 */
    int w14;                     /* 0x14 */
    unsigned int w18;            /* 0x18: bits 28..30 are set to 2 */
    unsigned short u1C;          /* 0x1C */
    unsigned char b1E;           /* 0x1E */
    unsigned char b1F;           /* 0x1F */
    int w20;                     /* 0x20 */
    int w24;                     /* 0x24 */
    int w28;                     /* 0x28 */
    unsigned short u2C;          /* 0x2C */
};

extern char *_12AglRenderMgr$s_pRenderTarget;
extern char _9AMtxConst$IDENTITY[];

extern void ResetCache__14AglPrimCmndBuf(struct AglPrimCmndBuf *self);
extern void AddProjMatrix__14AglPrimCmndBufRC6AMtx44(struct AglPrimCmndBuf *self, void *m);
extern void AddWtoCMatrix__14AglPrimCmndBufRC4AMtx(struct AglPrimCmndBuf *self, void *m);
extern void AddLtoWMatrix__14AglPrimCmndBufRC4AMtx(struct AglPrimCmndBuf *self, void *m);

void BeginRenderTarget__14AglPrimCmndBuf(struct AglPrimCmndBuf *self)
{
    unsigned int *range;
    int base;

    ResetCache__14AglPrimCmndBuf(self);
    AddProjMatrix__14AglPrimCmndBufRC6AMtx44(self, _12AglRenderMgr$s_pRenderTarget + 0x1C0);
    AddWtoCMatrix__14AglPrimCmndBufRC4AMtx(self, _12AglRenderMgr$s_pRenderTarget + 0x100);
    AddLtoWMatrix__14AglPrimCmndBufRC4AMtx(self, _9AMtxConst$IDENTITY);
    self->u2C = 0;
    self->b1E = 0;
    self->b1F = 0;
    range = (unsigned int *)&self->w14;
    range[1] = (range[1] & 0x8FFFFFFF) | 0x20000000;
    base = self->w14;
    self->w28 = base + self->u2C * 24;
    self->w24 = base + self->u1C * 24;
    self->w20 = self->w28;
}
