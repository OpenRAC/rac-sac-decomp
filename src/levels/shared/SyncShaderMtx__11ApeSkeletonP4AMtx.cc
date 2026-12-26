/* SyncShaderMtx__11ApeSkeletonP4AMtx -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the matrix of every bone for the shaders: the matrix of the bone, scaled first when the
 * animation scales the bones, times the bind matrix of the bone. Without scaling, bone 0 is handled before
 * the loop.
 *
 * The guard object has no data and its destructor is empty; the retail frame has 16 bytes for it that no
 * instruction uses.
 */

typedef int u128 __attribute__((mode(TI)));

struct AVec3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} __attribute__((aligned(16)));

struct AMtx {
    u128 row[4];                    /* 0x00 */

    AMtx(const AMtx &other)
    {
        u128 row0 = other.row[0];
        u128 row1 = other.row[1];
        u128 row2 = other.row[2];
        u128 row3 = other.row[3];

        row[0] = row0;
        row[1] = row1;
        row[2] = row2;
        row[3] = row3;
    }
};

struct ApeBoneDef {
    AMtx bind;                      /* 0x00 */
    char pad_40[0x30];
};

struct ApeSkeletonDef {
    char pad_00[8];
    ApeBoneDef *bones;              /* 0x08 */
};

union ApeSkeletonFlags {
    unsigned long bits;
    struct {
        unsigned int field_00;      /* 0x00 */
        unsigned short boneCount;   /* 0x04 */
        unsigned short field_06;    /* 0x06 */
    } parts;
};

const unsigned long SKELETON_SCALED = 0x200000000000000UL;

struct ApeSkeleton {
    char pad_00[0x20];
    ApeSkeletonDef *def;            /* 0x20 */
    char pad_24[4];
    ApeSkeletonFlags flags;         /* 0x28 */
    char pad_30[8];
    AMtx *mtx;                      /* 0x38 */
    AVec3 *scale;                   /* 0x3C */
};

class ShaderMtxGuard {
public:
    ~ShaderMtxGuard() {}
};

extern "C" {
extern AMtx *PreScale__4AMtxRC5AVec3(AMtx *self, const AVec3 *scale);
extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *self, const AMtx *a, const AMtx *b);
}

extern "C" void SyncShaderMtx__11ApeSkeletonP4AMtx(ApeSkeleton *self, AMtx *out)
{
    ShaderMtxGuard guard;

    if (self->flags.bits & SKELETON_SCALED) {
        for (int i = 0; i < self->flags.parts.boneCount; i++) {
            AMtx scaled(self->mtx[i]);

            PreScale__4AMtxRC5AVec3(&scaled, &self->scale[i]);
            Mul__4AMtxRC4AMtxT1(&out[i], &self->def->bones[i].bind, &scaled);
        }
    } else {
        Mul__4AMtxRC4AMtxT1(&out[0], &self->def->bones[0].bind, &self->mtx[0]);
        for (int i = 1; i < self->flags.parts.boneCount; i++) {
            Mul__4AMtxRC4AMtxT1(&out[i], &self->def->bones[i].bind, &self->mtx[i]);
        }
    }
}
