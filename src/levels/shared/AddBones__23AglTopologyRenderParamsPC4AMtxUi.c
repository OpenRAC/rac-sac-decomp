/* AddBones__23AglTopologyRenderParamsPC4AMtxUi -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the bone matrices of a mesh to the render buffer. The place of the first bone is taken out
 * of all of them and moved into the matrix of the mesh. The retail code also stores each sum and the
 * negated place in a temporary on the stack that is never read, and it copies the place of each bone
 * to the buffer, then overwrites it there with the moved one.
 */

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;

typedef struct AMtx { AVec3 r[4]; } AMtx;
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

static __inline__ vfreg EeVuAdd(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vadd.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ vfreg EeVuNeg(vfreg a)
{
    vfreg r;

    __asm__("vsub.xyzw %0,$vf0,%1" : "=j"(r) : "j"(a));
    return r;
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

/* The assignments: the result is built in a temporary, then copied to out. */
static __inline__ void VecSetSum(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuAdd(EeVuLoad(a), EeVuLoad(b)));
    EeVuStore(out, EeVuLoad(&result));
}

typedef struct AglTopologyRenderParams {
    AMtx mtx;                       /* 0x00 */
    char pad_40[0x10];
    AMtx *bones;                    /* 0x50 */
    int unk_54;
    unsigned char boneCount;        /* 0x58 */
} AglTopologyRenderParams;

typedef struct ApeMemBuffer {
    char pad_00[0x10];
    char *next;                     /* 0x10 */
} ApeMemBuffer;

extern ApeMemBuffer _15AglRenderBuffer$s_renderBuf;
extern AVec3 *Mul33__5AVec3RC5AVec3RC4AMtx(AVec3 *out, const AVec3 *v, const AMtx *m);
extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int size, unsigned int alignment);

static __inline__ void CopyMtx(AMtx *out, const AMtx *in)
{
    vfreg r0 = EeVuLoad(&in->r[0]);
    vfreg r1 = EeVuLoad(&in->r[1]);
    vfreg r2 = EeVuLoad(&in->r[2]);
    vfreg r3 = EeVuLoad(&in->r[3]);

    EeVuStore(&out->r[0], r0);
    EeVuStore(&out->r[1], r1);
    EeVuStore(&out->r[2], r2);
    EeVuStore(&out->r[3], r3);
}

static __inline__ void Negate(AVec3 *v)
{
    AVec3 result;

    EeVuStore(&result, EeVuNeg(EeVuLoad(v)));
    EeVuStore(v, EeVuLoad(&result));
}

static __inline__ void *Reserve(unsigned int size)
{
    char *place;

    size = ApeAlign__H1ZUi_X01Ui_X01(size, 16);
    place = _15AglRenderBuffer$s_renderBuf.next;
    _15AglRenderBuffer$s_renderBuf.next = place + size;
    return place;
}

void AddBones__23AglTopologyRenderParamsPC4AMtxUi(AglTopologyRenderParams *self, const AMtx *bones, unsigned int count)
{
    AVec3 offset;
    AVec3 moved;
    AMtx *out;
    const AMtx *in;

    VecCopy(&offset, &bones->r[3]);
    Mul33__5AVec3RC5AVec3RC4AMtx(&moved, &offset, &self->mtx);
    VecSetSum(&self->mtx.r[3], &moved, &self->mtx.r[3]);
    Negate(&offset);
    self->bones = Reserve(count * sizeof(AMtx));
    out = self->bones;
    in = bones;
    self->boneCount = count;
    while (count-- != 0) {
        CopyMtx(out, in++);
        VecSetSum(&out->r[3], &offset, &out->r[3]);
        out++;
    }
}
