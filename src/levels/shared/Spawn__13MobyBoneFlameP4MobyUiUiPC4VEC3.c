/* Spawn__13MobyBoneFlameP4MobyUiUiPC4VEC3 -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches a flame to one bone of a moby, at an offset from that bone, and keeps
 * the value that marks it as active. The flame is removed again when it cannot be attached.
 */

typedef struct { float x, y, z; } VEC3;
struct MobyBoneFlame;

/* One virtual method: the adjustment of the object, then the code. */
typedef struct MobyBoneFlameRemove {
    short delta;
    short index;
    void (*call)(void *self, void *moby);
} MobyBoneFlameRemove;

typedef struct MobyBoneFlameMethod {
    short delta;
    short index;
    int (*call)(void *self, void *moby);
} MobyBoneFlameMethod;

typedef struct MobyBoneFlameVTable {
    char pad_00[0x10];
    MobyBoneFlameRemove remove;              /* 0x10 */
    MobyBoneFlameMethod attach;              /* 0x18 */
    MobyBoneFlameMethod detach;              /* 0x20 */
} MobyBoneFlameVTable;

typedef struct MobyBoneFlame {
    char pad_00[0x8];
    const MobyBoneFlameVTable *vtable;      /* 0x08 */
    float flameCount;                       /* 0x0C */
    float smokeCount;                       /* 0x10 */
    float sparkCount;                       /* 0x14 */
    unsigned int bone;                      /* 0x18 */
    VEC3 offset;                            /* 0x1C */
    void *moby;                             /* 0x28 */
    unsigned int active;                    /* 0x2C */
} MobyBoneFlame;

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Spawn__13MobyBoneFlameP4MobyUiUiPC4VEC3(MobyBoneFlame *self, void *moby, unsigned int active, unsigned int bone, const VEC3 *offset)
{
    if (!self->vtable->attach.call((char *)self + self->vtable->attach.delta, moby)) {
        self->vtable->remove.call((char *)self + self->vtable->remove.delta, moby);
        return;
    }
    self->moby = moby;
    self->flameCount = self->smokeCount = self->sparkCount = 0.0f;
    self->active = active;
    self->bone = bone;
    CopyVec3(&self->offset, offset);
}
