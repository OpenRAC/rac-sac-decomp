/* BeginRenderTarget__14AglPrimCmndBuf -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the buffer for a render target: forgets the cached state, queues the
 * target's matrices and rewinds the vertex storage.
 */

struct AMtx {
    float m[4][4];
};

struct AMtx44 {
    float m[4][4];
};

struct VertexBlock {
    unsigned char *vertices;    /* 0x00 */
    unsigned int size : 28;     /* 0x04 */
    unsigned int type : 3;
    unsigned int flag : 1;
    unsigned short capacity;    /* 0x08 */
    unsigned char field_0A;     /* 0x0A */
    unsigned char field_0B;     /* 0x0B */
};

struct AglPrimCmndBuf {
    char pad_00[0x14];
    struct VertexBlock block;   /* 0x14 */
    unsigned char *first;       /* 0x20 */
    unsigned char *last;        /* 0x24 */
    unsigned char *next;        /* 0x28 */
    unsigned short count;       /* 0x2C */
};

struct RenderTarget {
    char pad_000[0x100];
    struct AMtx worldToCamera;  /* 0x100 */
    char pad_140[0x80];
    struct AMtx44 projection;   /* 0x1C0 */
};

extern struct RenderTarget *_12AglRenderMgr$s_pRenderTarget;
extern const struct AMtx _9AMtxConst$IDENTITY;
extern void ResetCache__14AglPrimCmndBuf(struct AglPrimCmndBuf *self);
extern void AddProjMatrix__14AglPrimCmndBufRC6AMtx44(struct AglPrimCmndBuf *self, const struct AMtx44 *matrix);
extern void AddWtoCMatrix__14AglPrimCmndBufRC4AMtx(struct AglPrimCmndBuf *self, const struct AMtx *matrix);
extern void AddLtoWMatrix__14AglPrimCmndBufRC4AMtx(struct AglPrimCmndBuf *self, const struct AMtx *matrix);

static __inline__ void SetType(struct VertexBlock *block, unsigned int type)
{
    block->type = type;
}

void BeginRenderTarget__14AglPrimCmndBuf(struct AglPrimCmndBuf *self)
{
    ResetCache__14AglPrimCmndBuf(self);
    AddProjMatrix__14AglPrimCmndBufRC6AMtx44(self, &_12AglRenderMgr$s_pRenderTarget->projection);
    AddWtoCMatrix__14AglPrimCmndBufRC4AMtx(self, &_12AglRenderMgr$s_pRenderTarget->worldToCamera);
    AddLtoWMatrix__14AglPrimCmndBufRC4AMtx(self, &_9AMtxConst$IDENTITY);
    self->count = 0;
    self->block.field_0A = 0;
    self->block.field_0B = 0;
    SetType(&self->block, 2);
    self->last = self->block.vertices + self->block.capacity * 0x18;
    self->next = self->first = self->block.vertices + self->count * 0x18;
}
