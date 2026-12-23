/* Render__21AglStaticPtlContainerRC4AMtxP8AglLightUi -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the ring buffer of static particles and prepares a small translucent
 * red sphere at the position of each one.
 */

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) AVec3;
typedef struct { AVec3 center; } ApeSphere;
typedef struct { unsigned char c[4]; } ApeRGBA;
typedef struct AMtx AMtx;
typedef struct AglLight AglLight;

typedef struct AglStaticPtl {
    AVec3 pos;                      /* 0x00 */
} AglStaticPtl;

typedef struct StaticPtlRingBuf {
    int field_00;
    AglStaticPtl *begin;            /* 0x04 */
    AglStaticPtl *end;              /* 0x08 */
    AglStaticPtl *tail;             /* 0x0C */
    AglStaticPtl *head;             /* 0x10 */
    int capacity;                   /* 0x14 */
    int count;                      /* 0x18 */
} StaticPtlRingBuf;

typedef struct AglStaticPtlContainer {
    char pad_00[0x50];
    StaticPtlRingBuf *particles;    /* 0x50 */
} AglStaticPtlContainer;

extern void SetCenter__9ApeSphereRC5AVec3(ApeSphere *sphere, const AVec3 *v);
extern void SetRadius__9ApeSpheref(ApeSphere *sphere, float radius);
extern void Set__7ApeRGBAUcUcUcUc(ApeRGBA *self, unsigned char r, unsigned char g, unsigned char b, unsigned char a);

static __inline__ AglStaticPtl *RingBuf_First(StaticPtlRingBuf *self)
{
    return self->count ? self->head : 0;
}

static __inline__ AglStaticPtl *RingBuf_Next(StaticPtlRingBuf *self, AglStaticPtl *ptl)
{
    AglStaticPtl *next = ptl + 1;

    next = next == self->end ? self->begin : next;
    return next != self->tail ? next : 0;
}

int Render__21AglStaticPtlContainerRC4AMtxP8AglLightUi(AglStaticPtlContainer *self, const AMtx *mtx, AglLight *lights, unsigned int nLights)
{
    AglStaticPtl *ptl;

    for (ptl = RingBuf_First(self->particles); ptl != 0; ptl = RingBuf_Next(self->particles, ptl)) {
        ApeSphere sphere;
        ApeRGBA color;

        SetCenter__9ApeSphereRC5AVec3(&sphere, &ptl->pos);
        SetRadius__9ApeSpheref(&sphere, 0.25f);
        Set__7ApeRGBAUcUcUcUc(&color, 0xFF, 0, 0, 0x40);
    }
    return 1;
}
