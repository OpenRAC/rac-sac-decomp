/* SetName__11AglTopologyPCc -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Names the topology and every stream attached to it.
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

void SetName__11AglTopologyPCc(AglTopology *self, const char *name)
{
    u32 i;

    self->name = name;
    for (i = 0; i < self->slotCount; i++) {
        self->slots[i].stream->name = self->name;
    }
}
