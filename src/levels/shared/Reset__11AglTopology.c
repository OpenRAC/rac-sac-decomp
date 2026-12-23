/* Reset__11AglTopology -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties the topology: no streams, default flags, unit bounds and no name.
 */

typedef unsigned int u32;

typedef struct VEC4f {
    float x, y, z, w;
} __attribute__((aligned(16))) VEC4f;

typedef struct AglStream {
    char pad_00[0x14];
    const char *name;                       /* 0x14 */
} AglStream;

typedef struct AglTopologySlot {
    AglStream *stream;                      /* 0x0 */
    int unk_4;                              /* 0x4 */
} AglTopologySlot;

typedef struct AglTopology {
    char pad_000[0x10];
    AglTopologySlot slots[32];              /* 0x010 */
    unsigned short slotCount;               /* 0x110 */
    u32 flag0 : 1;                          /* 0x112 */
    u32 flag1 : 1;
    u32 flag2 : 1;
    VEC4f bounds;                           /* 0x120, center and radius */
    int unk_130;                            /* 0x130 */
    void *unk_134;                          /* 0x134 */
    void *shadowCaster;                     /* 0x138 */
    const char *name;                       /* 0x13C */
} AglTopology;

extern void *memset(void *dst, int value, u32 size);
extern const char D_FE_001291D8[];          /* "NOT SET" */

static __inline__ void Set(VEC4f *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

void Reset__11AglTopology(AglTopology *self)
{
    memset(self->slots, 0, sizeof(self->slots));
    self->slotCount = 0;
    self->flag0 = 0;
    self->flag1 = 0;
    self->flag2 = 1;
    Set(&self->bounds, 0.0f, 0.0f, 0.0f, 1.0f);
    self->name = D_FE_001291D8;
    self->unk_134 = self;
    self->shadowCaster = 0;
    self->unk_130 = 0;
}
