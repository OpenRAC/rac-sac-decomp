/* Serialize__12ApeCameraDefRQ33IFF9CameraDef6Header -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the definition of a camera: its name, its matrix, made from two axes and the position,
 * its field of view and two more numbers. The fourth components of the first, third and fourth
 * matrix rows are copied without being set, as in the retail code.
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

/* The cross product; the last component of the result is zero. */
static __inline__ vfreg EeVuCross(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.w %0,$vf0,$vf0\n\tvopmula.xyz ACC,%1,%2\n\tvopmsub.xyz %0,%2,%1" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

static __inline__ void VecCopy(AVec3 *out, const AVec3 *a)
{
    EeVuStore(out, EeVuLoad(a));
}

static __inline__ void VecSet(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void VecFromFloats(AVec3 *out, const float *value)
{
    VecSet(out, value[0], value[1], value[2]);
}

/* The vector operators build their result in a temporary and assign it; the retail code stores each
   copy, though it reads none of the temporaries again. */
static __inline__ void VecComputeCross(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    EeVuStore(&result, EeVuCross(EeVuLoad(a), EeVuLoad(b)));
    VecCopy(out, &result);
}

static __inline__ void VecCross(AVec3 *out, const AVec3 *a, const AVec3 *b)
{
    AVec3 result;

    VecComputeCross(&result, a, b);
    VecCopy(out, &result);
}

typedef struct CameraDefHeader {
    float axisX[3];             /* 0x00 */
    float axisZ[3];             /* 0x0C */
    float position[3];          /* 0x18 */
    float fov;                  /* 0x24 */
    int unk_28;                 /* 0x28 */
    int unk_2C;                 /* 0x2C */
    char name[32];              /* 0x30 */
} CameraDefHeader;

typedef struct ApeCameraDef {
    int unk_00[16];             /* 0x00 */
    char name[32];              /* 0x40 */
    int unk_60;                 /* 0x60 */
    int unk_64;                 /* 0x64 */
    AMtx mtx;                   /* 0x70 */
    float fov;                  /* 0xB0 */
} ApeCameraDef;

extern char *Strcpy__9ApeStringPcPCc(char *out, const char *text);

static __inline__ void SetAxisY(AVec3 *out, const CameraDefHeader *data)
{
    AVec3 z;
    AVec3 x;

    VecFromFloats(&z, data->axisZ);
    VecFromFloats(&x, data->axisX);
    VecCross(out, &z, &x);
}

static __inline__ void SetCameraMatrix(AMtx *out, const CameraDefHeader *data, const AVec3 *y)
{
    AVec3 x;
    AVec3 z;
    AVec3 position;

    VecFromFloats(&x, data->axisX);
    VecFromFloats(&z, data->axisZ);
    VecFromFloats(&position, data->position);
    VecCopy(&out->r[0], &x);
    VecCopy(&out->r[1], y);
    VecCopy(&out->r[2], &z);
    VecCopy(&out->r[3], &position);
}

static __inline__ AMtx *MtxCopy(AMtx *out, const AMtx *a)
{
    vfreg r0 = EeVuLoad(&a->r[0]);
    vfreg r1 = EeVuLoad(&a->r[1]);
    vfreg r2 = EeVuLoad(&a->r[2]);
    vfreg r3 = EeVuLoad(&a->r[3]);
    vfreg *q = (vfreg *)out;

    q[0] = r0;
    q[1] = r1;
    q[2] = r2;
    q[3] = r3;
    return out;
}

void Serialize__12ApeCameraDefRQ33IFF9CameraDef6Header(ApeCameraDef *self, const CameraDefHeader *header)
{
    AVec3 y;

    self->fov = header->fov;
    SetAxisY(&y, header);
    {
        AMtx mtx;

        SetCameraMatrix(&mtx, header, &y);
        Strcpy__9ApeStringPcPCc(self->name, header->name);
        self->unk_60 = header->unk_28;
        self->unk_64 = header->unk_2C;
        MtxCopy(&self->mtx, &mtx);
    }
}
