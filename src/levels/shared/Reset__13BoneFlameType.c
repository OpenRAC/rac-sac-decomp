/* Reset__13BoneFlameType -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stops and kills every active bone flame and clears the count of flames.
 */

typedef struct StopEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void (*function)(void *self, void *moby); /* 0x04 */
} StopEntry;

typedef struct KillEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*function)(void *self, void *moby); /* 0x04 */
} KillEntry;

typedef struct FlameVtable {
    char pad_00[0x10];
    StopEntry stop;                 /* 0x10 */
    char pad_18[0x20 - 0x18];
    KillEntry kill;                 /* 0x20 */
} FlameVtable;

typedef struct MobyBoneFlame {
    char pad_00[0x8];
    const FlameVtable *vtable;      /* 0x08 */
    char pad_0C[0x28 - 0xC];
    void *moby;                     /* 0x28 */
    int active;                     /* 0x2C */
} MobyBoneFlame;

typedef struct FlameCount {
    int active;
} FlameCount;

extern MobyBoneFlame D_L07_0039D6C0[4];
extern FlameCount D_L07_0025C6F4;

static __inline__ void Stop(MobyBoneFlame *self)
{
    const StopEntry *stop = &self->vtable->stop;

    stop->function((char *)self + stop->delta, self->moby);
}

static __inline__ void Kill(MobyBoneFlame *self)
{
    const KillEntry *kill = &self->vtable->kill;

    kill->function((char *)self + kill->delta, self->moby);
}

static __inline__ void Shutdown(MobyBoneFlame *self)
{
    if (self->active != 0) {
        Stop(self);
        Kill(self);
    }
}

void Reset__13BoneFlameType(void *self)
{
    unsigned int i;

    for (i = 0; i < 4; i++)
        Shutdown(&D_L07_0039D6C0[i]);
    D_L07_0025C6F4.active = 0;
}
