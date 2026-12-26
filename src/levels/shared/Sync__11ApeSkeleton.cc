/* Sync__11ApeSkeleton -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the matrix of every bone in the space of the skeleton when the bones have changed: the
 * matrix of the bone times that of its parent, which stands before it in the list. If the
 * animation scales the bones, the position of a bone is first multiplied by the scale of its
 * parent. The retail code also stores that product in a temporary that it does not read again,
 * and its frame has room for a matrix that no instruction uses.
 */

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef unsigned int vfreg __attribute__((mode(TI)));

static inline vfreg EeVuMul(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vmul.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

struct AVec3 {
    vfreg q;                        /* 0x00: x, y, z, w */

    AVec3() {}
    AVec3(const AVec3 &other) { q = other.q; }
    AVec3 &operator=(const AVec3 &other)
    {
        q = other.q;
        return *this;
    }

    /* Component by component. */
    void Mul(const AVec3 &a, const AVec3 &b)
    {
        AVec3 result;

        result.q = EeVuMul(a.q, b.q);
        *this = result;
    }
};

struct AMtx {
    AVec3 right;                    /* 0x00 */
    AVec3 up;                       /* 0x10 */
    AVec3 at;                       /* 0x20 */
    AVec3 pos;                      /* 0x30 */

    AMtx() {}
    AVec3 &GetPos() { return pos; }
    AMtx &operator=(const AMtx &other)
    {
        vfreg newRight = other.right.q;
        vfreg newUp = other.up.q;
        vfreg newAt = other.at.q;
        vfreg newPos = other.pos.q;

        right.q = newRight;
        up.q = newUp;
        at.q = newAt;
        pos.q = newPos;
        return *this;
    }
};

const unsigned long SKELETON_CHANGED = 1UL << 56; /* the bones have changed */
const unsigned long SKELETON_SCALED = 1UL << 57;  /* the animation scales the bones */

struct ApeSkeleton {
    char pad_00[0x28];
    union {
        unsigned long flags;        /* 0x28 */
        struct {
            int field_28;           /* 0x28 */
            unsigned short count;   /* 0x2C */
            unsigned short field_2E; /* 0x2E */
        } part;
    } state;
    int field_30;                   /* 0x30 */
    AMtx *local;                    /* 0x34 */
    AMtx *global;                   /* 0x38 */
    AVec3 *scale;                   /* 0x3C */
    const short *parent;            /* 0x40 */
};

extern "C" {
extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *self, const AMtx *a, const AMtx *b);
extern AVec3 *Mul__5AVec3RC5AVec3RC4AMtx(AVec3 *self, const AVec3 *vec, const AMtx *mtx);
}

extern "C" void Sync__11ApeSkeleton(ApeSkeleton *self)
{
    if (!(self->state.flags & SKELETON_CHANGED)) {
        return;
    }
    self->state.flags &= ~SKELETON_CHANGED;
    if (self->state.flags & SKELETON_SCALED) {
        self->global[0] = self->local[0];
        for (int i = 1; i < self->state.part.count; i++) {
            int parent = self->parent[i];
            const AMtx &parentMtx = self->global[parent];
            AVec3 pos;
            AMtx scaled;

            Mul__4AMtxRC4AMtxT1(&self->global[i], &self->local[i], &parentMtx);
            const AVec3 &parentScale = self->scale[parent];

            pos.Mul(self->local[i].GetPos(), parentScale);
            Mul__5AVec3RC5AVec3RC4AMtx(&self->global[i].GetPos(), &pos, &parentMtx);
        }
    } else {
        self->global[0] = self->local[0];
        for (int i = 1; i < self->state.part.count; i++) {
            Mul__4AMtxRC4AMtxT1(&self->global[i], &self->local[i], &self->global[self->parent[i]]);
        }
    }
}
