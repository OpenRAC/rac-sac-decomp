/* KillEffect__11BoneOrbiterP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shuts the orbiting bone down through its virtual method, marks it inactive and
 * lowers the number of live ones.
 */

struct Moby;

typedef struct VMethod {
    short offset;                           /* 0x0 */
    short index;                            /* 0x2 */
    int (*call)(void *self, struct Moby *moby); /* 0x4 */
} VMethod;

typedef struct BoneOrbiter {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    const VMethod *vtable;                  /* 0x08 */
    char pad_0C[0x24];
    int active;                             /* 0x30 */
} BoneOrbiter;

/* The number of live bones. */
typedef struct BoneOrbiterCount {
    int value;                              /* 0x0 */
} BoneOrbiterCount;

extern BoneOrbiterCount D_L05_002039A0;

void KillEffect__11BoneOrbiterP4Moby(BoneOrbiter *self, struct Moby *moby)
{
    self->vtable[4].call((char *)self + self->vtable[4].offset, moby);
    self->active = 0;
    D_L05_002039A0.value--;
}
