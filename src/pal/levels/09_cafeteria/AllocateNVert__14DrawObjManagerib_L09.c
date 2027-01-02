/* AllocateNVert__14DrawObjManagerib -- 284 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Reserves vertices in the pool, then in the effect frame memory unless it is
 * closed, then in the stream buffer; returns null when nothing has room.
 */

typedef struct { unsigned char c[4]; } APERGBA;
typedef struct { float x, y; } AVec2;
typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct { u128 q; } AVec3;

typedef struct DrawVert {
    AVec3 pos;                              /* 0x00 */
    AVec2 uv;                               /* 0x10 */
    APERGBA color;                          /* 0x18 */
    int pad_1C;
} DrawVert;

/* The manager in the levels that carry the effect frame memory. */
typedef struct FxDrawObjManager {
    char pad_00[0x138C0];
    DrawVert vert[0x1800];
    int nVert;                              /* +0x00 */
    char pad_04[0x4C];
    char *meshCur;                          /* +0x50 */
    char *meshTop;                          /* +0x54 */
    char pad_58[0x304];
    char *twoFrameStart[2];                 /* +0x35C */
    char *twoFrameEnd[2];                   /* +0x364 */
    char *twoFrameCur[2];                   /* +0x36C */
    char *oneFrameStart;                    /* +0x374 */
    char *oneFrameEnd;                      /* +0x378 */
    char *oneFrameCur;                      /* +0x37C */
    signed char frame;                      /* +0x380 */
    char pad_381[0x1F];
    unsigned char frameMemoryClosed;        /* +0x3A0 */
} FxDrawObjManager;

extern unsigned int D_L09_0027DF8C;

DrawVert *AllocateNVert__14DrawObjManagerib(FxDrawObjManager *self, int count, int usePool)
{
    char *mesh;
    unsigned int size;

    if (usePool) {
        if (self->nVert + count < 0x1800) {
            self->nVert += count;
            return &self->vert[self->nVert - count];
        }
    } else {
        if ((unsigned int)(self->nVert + count) < D_L09_0027DF8C) {
            self->nVert += count;
            return &self->vert[self->nVert - count];
        }
    }
    size = count * sizeof(DrawVert);
    if (!self->frameMemoryClosed) {
        char *end = self->oneFrameEnd;
        char *start = self->oneFrameCur;

        if ((unsigned int)(end - start) > size) {
            self->oneFrameCur = start + size;
            return (DrawVert *)start;
        }
        if ((unsigned int)(self->twoFrameEnd[0] - self->twoFrameCur[0]) > size) {
            self->twoFrameCur[0] += size;
            return (DrawVert *)self->twoFrameStart[0];
        }
        if ((unsigned int)(self->twoFrameEnd[1] - self->twoFrameCur[1]) > size) {
            self->twoFrameCur[1] += size;
            return (DrawVert *)self->twoFrameStart[1];
        }
    }
    mesh = self->meshCur;
    if (self->meshTop - mesh - 1 > size) {
        self->meshCur = mesh + size;
        return (DrawVert *)mesh;
    }
    return 0;
}
