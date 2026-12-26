/* CalcUVXFormMtx33__15AglMaterialAnim -- 844 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the matrix that moves and turns the texture coordinates of an animated material: the turn
 * goes around a pivot, and the moves come from the first two channels or from a page of pictures.
 * The flags are those of the static matrices; the first matrix has nothing to construct, so the
 * retail code only tests and sets its flag. The fourth components of the local rows are never set;
 * they are copied and added with the others. With a turn, the retail code also stores the sum of
 * the third row and the move in a local row that it never reads.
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

typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct Pivot { float x, y; } Pivot;

typedef struct AglMaterialAnimChannel {
    char pad_00[4];
    float steps;                            /* 0x04 */
    char pad_08[0x10];
    Pivot pivot;                            /* 0x18 */
    char pad_20[4];
    float value;                            /* 0x24 */
    char pad_28[8];
} AglMaterialAnimChannel;

typedef struct AglMaterialAnim {
    int frame;                              /* 0x00 */
    unsigned char flipBook;                 /* 0x04 */
    AglMaterialAnimChannel channels[3];     /* 0x08 */
} AglMaterialAnim;

extern const AMtx _9AMtxConst$IDENTITY;
extern const AVec3 _10AVec3Const$UNIT_Z;
extern AMtx D_FE_002251E0;
extern int D_FE_00225220;
extern AMtx D_FE_00225230;
extern int D_FE_00225270;
extern AMtx D_FE_00225280;
extern int D_FE_002252C0;
extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *out, const AMtx *a, const AMtx *b);
extern AMtx *MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(AMtx *out, const AVec3 *axis, float angle);

static __inline__ float GetValue(const AglMaterialAnimChannel *self)
{
    float value;

    if (self->steps == 0.0f) {
        value = self->value;
    } else {
        float step = (float)(int)(self->value * self->steps);

        value = step / self->steps;
    }
    return value;
}

static __inline__ float GetColumn(const AglMaterialAnimChannel *row, float columns)
{
    float t = row->value * row->steps;
    float column;

    t -= (float)(int)t;
    column = (float)(int)(t * columns);
    return column / columns;
}

static __inline__ void SetRows(AMtx *out, const AVec3 *r0, const AVec3 *r1, const AVec3 *r2, const AVec3 *r3)
{
    u128 q0 = *(const u128 *)r0;
    u128 q1 = *(const u128 *)r1;
    u128 q2 = *(const u128 *)r2;
    u128 q3 = *(const u128 *)r3;

    *(u128 *)&out->r[0] = q0;
    *(u128 *)&out->r[1] = q1;
    *(u128 *)&out->r[3] = q3;
    *(u128 *)&out->r[2] = q2;
}

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    u128 q0 = *(const u128 *)&in->r[0];
    u128 q1 = *(const u128 *)&in->r[1];
    u128 q2 = *(const u128 *)&in->r[2];
    u128 q3 = *(const u128 *)&in->r[3];

    *(u128 *)&out->r[0] = q0;
    *(u128 *)&out->r[1] = q1;
    *(u128 *)&out->r[2] = q2;
    *(u128 *)&out->r[3] = q3;
}

static __inline__ void SetVec(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void SetRow(AMtx *m, int i, const AVec3 *row)
{
    *(u128 *)&m->r[i] = *(const u128 *)row;
}

static __inline__ const Pivot *GetPivot(const AglMaterialAnimChannel *self)
{
    return &self->pivot;
}

AMtx *CalcUVXFormMtx33__15AglMaterialAnim(AglMaterialAnim *self)
{
    float u = GetValue(&self->channels[0]);
    float v = GetValue(&self->channels[1]);
    float angle;
    AVec3 row;

    if (self->flipBook)
        u = GetColumn(&self->channels[1], self->channels[0].steps);
    if (!D_FE_00225220)
        D_FE_00225220 = 1;
    angle = GetValue(&self->channels[2]);
    if (angle != 0.0f) {
        const Pivot *pivot;

        MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(&D_FE_002251E0, &_10AVec3Const$UNIT_Z, angle * 6.28318531f);
        pivot = GetPivot(&self->channels[2]);
        if (!D_FE_00225270) {
            CopyMatrix(&D_FE_00225230, &_9AMtxConst$IDENTITY);
            D_FE_00225270 = 1;
        }
        SetVec(&row, -pivot->x, -pivot->y, 1.0f);
        SetRow(&D_FE_00225230, 2, &row);
        if (!D_FE_002252C0) {
            CopyMatrix(&D_FE_00225280, &_9AMtxConst$IDENTITY);
            D_FE_002252C0 = 1;
        }
        SetVec(&row, pivot->x, pivot->y, 1.0f);
        SetRow(&D_FE_00225280, 2, &row);
        {
            AMtx turn;
            AVec3 offset;

            Mul__4AMtxRC4AMtxT1(&turn, &D_FE_002251E0, &D_FE_00225280);
            Mul__4AMtxRC4AMtxT1(&D_FE_002251E0, &D_FE_00225230, &turn);
            SetVec(&offset, u, v, 1.0f);
            EeVuStore(&row, EeVuAdd(EeVuLoad(&D_FE_002251E0.r[2]), EeVuLoad(&offset)));
            EeVuStore(&D_FE_002251E0.r[2], EeVuLoad(&row));
        }
    } else {
        SetVec(&row, u, v, 1.0f);
        SetRows(&D_FE_002251E0, &_9AMtxConst$IDENTITY.r[0], &_9AMtxConst$IDENTITY.r[1], &row, &_9AMtxConst$IDENTITY.r[3]);
    }
    return &D_FE_002251E0;
}
