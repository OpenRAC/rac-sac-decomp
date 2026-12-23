/* MobyBoneFlame_Spawn__FP4MobyUiUiPC4VEC3 -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a bone of an object on fire. At most three flames burn at a time, and an object
 * that already has one gets no other.
 */

struct Moby;
struct MobyBoneFlame;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VirtualMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*call)(void *self, struct Moby *moby); /* 0x04 */
} VirtualMethod;

typedef struct FlameVtable {
    VirtualMethod unk_00;           /* 0x00 */
    VirtualMethod unk_08;           /* 0x08 */
    struct {
        short delta;                /* 0x10 */
        short index;                /* 0x12 */
        void (*call)(void *self, struct Moby *moby); /* 0x14 */
    } unk_10;
    VirtualMethod unk_18;           /* 0x18 */
} FlameVtable;

typedef struct MobyBoneFlame {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const FlameVtable *vtable;      /* 0x08 */
    int unk_0C;                     /* 0x0C */
    int unk_10;                     /* 0x10 */
    int unk_14;                     /* 0x14 */
    unsigned int bone;              /* 0x18 */
    VEC3 offset;                    /* 0x1C */
    struct Moby *moby;              /* 0x28 */
    unsigned int active;            /* 0x2C */
} MobyBoneFlame;

typedef struct FlameCount {
    unsigned int active;
} FlameCount;

extern FlameCount D_L07_0025C6F4;
extern MobyBoneFlame D_L07_0039D6C0[4];

static __inline__ int IsActive(const MobyBoneFlame *self)
{
    return self->active != 0;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Start(MobyBoneFlame *self, struct Moby *moby, unsigned int time, unsigned int bone,
                             const VEC3 *offset)
{
    if (!self->vtable->unk_18.call((char *)self + self->vtable->unk_18.delta, moby)) {
        self->vtable->unk_10.call((char *)self + self->vtable->unk_10.delta, moby);
    } else {
        self->moby = moby;
        self->active = time;
        self->bone = bone;
        self->unk_14 = 0;
        self->unk_10 = 0;
        self->unk_0C = 0;
        CopyVector(&self->offset, offset);
    }
}

void MobyBoneFlame_Spawn__FP4MobyUiUiPC4VEC3(struct Moby *moby, unsigned int time, unsigned int bone,
                                              const VEC3 *offset)
{
    unsigned int i;

    if (D_L07_0025C6F4.active >= 3)
        return;
    for (i = 0; i < 4; i++) {
        if (D_L07_0039D6C0[i].moby == moby)
            break;
    }
    if (i != 4 && IsActive(&D_L07_0039D6C0[i]))
        return;
    for (i = 0; i < 4; i++) {
        if (!IsActive(&D_L07_0039D6C0[i]))
            break;
    }
    if (i == 4)
        return;
    Start(&D_L07_0039D6C0[i], moby, time, bone, offset);
    D_L07_0025C6F4.active++;
}
