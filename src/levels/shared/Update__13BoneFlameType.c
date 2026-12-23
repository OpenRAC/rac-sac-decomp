/* Update__13BoneFlameType -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down the active bone flames and kills those whose time has run out.
 */

typedef struct VirtualEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*function)(void *self, void *moby); /* 0x04 */
} VirtualEntry;

typedef struct MobyBoneFlame {
    char pad_00[0x8];
    const VirtualEntry *vtable;     /* 0x08 */
    char pad_0C[0x28 - 0xC];
    void *moby;                     /* 0x28 */
    int active;                     /* 0x2C */
} MobyBoneFlame;

typedef struct FlameCount {
    int active;
} FlameCount;

extern MobyBoneFlame D_L07_0039D6C0[4];
extern FlameCount D_L07_0025C6F4;

static __inline__ void Kill(MobyBoneFlame *self)
{
    const VirtualEntry *kill = &self->vtable[4];

    kill->function((char *)self + kill->delta, self->moby);
}

static __inline__ void Tick(MobyBoneFlame *self)
{
    if (self->active != 0) {
        if (--self->active == 0) {
            Kill(self);
            D_L07_0025C6F4.active--;
        }
    }
}

void Update__13BoneFlameType(void *self)
{
    unsigned int i;

    for (i = 0; i < 4; i++)
        Tick(&D_L07_0039D6C0[i]);
}
