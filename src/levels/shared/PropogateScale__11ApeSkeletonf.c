/* PropogateScale__11ApeSkeletonf -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies the scale of every bone but the first by the scale of its parent; no component
 * becomes larger than the limit. The retail code also stores the old scale in the local that the
 * product then overwrites, and the scale of the parent and the product in temporaries that it
 * never reads.
 */

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef unsigned int vfreg __attribute__((mode(TI)));
typedef struct VfMem { vfreg v; } VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

static __inline__ vfreg EeVuMul(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vmul.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

static __inline__ void VecSetProduct(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuMul(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

typedef struct ApeBoneDef {
    int unk_00[25];             /* 0x00 */
    short parent;               /* 0x64 */
} ApeBoneDef;

typedef struct ApeBone {
    const ApeBoneDef *def;      /* 0x00 */
    int unk_04[3];              /* 0x04 */
} ApeBone;

typedef struct ApeSkeleton {
    int unk_00[11];             /* 0x00 */
    unsigned short boneCount;   /* 0x2C */
    ApeBone *bones;             /* 0x30 */
    int unk_34[2];              /* 0x34 */
    AVec3 *scales;              /* 0x3C */
} ApeSkeleton;

static __inline__ AVec3 *GetScale(ApeSkeleton *self, int bone)
{
    return &self->scales[bone];
}

static __inline__ ApeBone *GetBone(ApeSkeleton *self, int bone)
{
    return &self->bones[bone];
}

void PropogateScale__11ApeSkeletonf(ApeSkeleton *self, float limit)
{
    unsigned int i;

    for (i = 1; i < self->boneCount; i++) {
        AVec3 scale;
        AVec3 parent;
        int j;

        EeVuStore(&scale, EeVuLoad(GetScale(self, i)));
        EeVuStore(&parent, EeVuLoad(GetScale(self, GetBone(self, i)->def->parent)));
        VecSetProduct(&scale, &parent, &scale);
        for (j = 0; j < 3; j++) {
            if ((&scale.x)[j] > limit) {
                (&scale.x)[j] = limit;
            }
        }
        VecCopy(&self->scales[i], &scale);
    }
}
