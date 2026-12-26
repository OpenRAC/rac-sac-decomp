/* NightWatchmanMobile_PostAnimCallback__FP4Moby -- 1628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After animation, updates the states and effects of a walking watchman and the direction
 * of his arm, draws the card in his hand and the light on it, and the glow in front of it.
 * The scroll offset is copied twice before it is passed on, as in the original. The retail
 * code also stores the first sum of the position of the light, which the second overwrites
 * before it is read, sets the second row of the identity matrix again to what it holds,
 * computes the place of the glow with the fourth components of two vectors that it never sets,
 * and stores that place in a temporary that it never reads.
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

/* base + a * s with a float, through the accumulator. */
static __inline__ vfreg EeVuMAddFloat(vfreg base, vfreg a, float s)
{
    int t;
    vfreg f;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(f) : "d"(t));
    __asm__("vadda.xyzw ACC,$vf0,%1\n\tvmaddx.xyzw %0,%2,%3x" : "=j"(r) : "j"(base), "j"(a), "j"(f));
    return r;
}

/* The vector operators build their result in a temporary and assign it. */
static __inline__ void Assign(AVec3 *out, const AVec3 *v)
{
    EeVuStore(out, EeVuLoad(v));
}

/* base + a * s */
static __inline__ void ScaleAdd(AVec3 *out, const AVec3 *base, const AVec3 *a, float s)
{
    AVec3 t;

    EeVuStore(&t, EeVuMAddFloat(EeVuLoad(base), EeVuLoad(a), s));
    Assign(out, &t);
}

static __inline__ void SetXYZ(AVec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct MATRIX43 {
    VEC3 row[3];                    /* 0x00 */
    VEC3 pos;                       /* 0x24 */
} MATRIX43;

typedef struct UV { float u, v; } UV;

typedef struct StateMachine {
    char pad_00[0x14];
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;                     /* 0x00 */
} EffectCallbackManager;

typedef struct NightWatchmanContent {
    char pad_00[8];
    VEC3 lightPos;                  /* 0x08 */
    VEC3 armDir;                    /* 0x14 */
    VEC3 armPos;                    /* 0x20 */
    char pad_2C[0x40];
    VEC3 cardStart;                 /* 0x6C */
    float scroll;                   /* 0x78 */
    VEC3 cardOffset;                /* 0x7C */
    unsigned char cardIsNew;        /* 0x88 */
    unsigned char cardShown;        /* 0x89 */
    char pad_8A[6];
    EffectCallbackManager effects;  /* 0x90 */
    StateMachine machine;           /* 0x94 */
} NightWatchmanContent;

typedef struct NightWatchmanParams {
    char pad_00[0x47];
    unsigned char red;              /* 0x47 */
    unsigned char green;            /* 0x48 */
    unsigned char blue;             /* 0x49 */
} NightWatchmanParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    NightWatchmanParams *params;    /* 0x54 */
    NightWatchmanContent *state;    /* 0x58 */
} Moby;

extern unsigned int g_nwsElbowJoint;
extern const AMtx _9AMtxConst$IDENTITY;
extern const void *D_L01_0026C6EC;
extern unsigned int D_L01_0026C6E8;
extern const UV D_L01_002AD478[];
extern unsigned int D_L01_003B2598;
extern float D_L01_0026C70C;
extern float D_L01_0026C710;
extern float D_L01_0026C714;
extern float sqrtf(float x);
extern void *memset(void *to, int value, unsigned int size);
extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *self, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *self, Moby *moby);
extern void MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(const Moby *moby, MATRIX4 *out, unsigned int bone);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *v);
extern void NightWatchmanRoot_UpdateSpotlightPos__FP4Moby(Moby *self);
extern void NightWatchmanRoot_DrawCard__FP4MobyPC7MATRIX4(Moby *self, const MATRIX4 *matrix);

extern void *DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
    const void *vertices, unsigned int count, const MATRIX43 *matrix, const UV *offset, const UV *scale,
    unsigned int color, unsigned int material, int cull);

extern void CreateMatrixFromFace__14DrawObjManagerRC5AVec3R4AMtx(const AVec3 *face, AMtx *out);

extern void SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(int sides, float radius,
    const MATRIX43 *matrix, unsigned int color, unsigned int material, float length, int capped, int flag, int blend);

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Add3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale3(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void AddScaled3(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float LengthSq3(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Normalize3(VEC3 *out, const VEC3 *v)
{
    float lengthSq = LengthSq3(v);
    float length;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        length = sqrtf(lengthSq);
        Scale3(out, v, 1.0f / length);
    }
}

/* Gives a vector the wanted length; one that is almost zero is left alone. */
static __inline__ void SetLength3(VEC3 *out, const VEC3 *v, float length)
{
    float lengthSq = LengthSq3(v);

    if (!(lengthSq < 9.5367431640625e-07f))
        Scale3(out, v, length / sqrtf(lengthSq));
}

static __inline__ void FromVec3(AVec3 *out, const VEC3 *v)
{
    SetXYZ(out, v->x, v->y, v->z);
}

static __inline__ void ToVec3(VEC3 *out, const AVec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ AVec3 *Row(AMtx *m, int row)
{
    return &m->r[row];
}

static __inline__ void AssignMtx(AMtx *out, const AMtx *in)
{
    vfreg row0 = EeVuLoad(&in->r[0]);
    vfreg row1 = EeVuLoad(&in->r[1]);
    vfreg row2 = EeVuLoad(&in->r[2]);
    vfreg row3 = EeVuLoad(&in->r[3]);

    EeVuStore(&out->r[0], row0);
    EeVuStore(&out->r[1], row1);
    EeVuStore(&out->r[2], row2);
    EeVuStore(&out->r[3], row3);
}

static __inline__ VEC3 *Row43(MATRIX43 *m, int row)
{
    return &m->row[row];
}

static __inline__ void ToPlain(MATRIX43 *out, AMtx *m)
{
    ToVec3(&out->row[0], Row(m, 0));
    ToVec3(Row43(out, 1), Row(m, 1));
    ToVec3(Row43(out, 2), Row(m, 2));
    ToVec3(Row43(out, 3), Row(m, 3));
}

void NightWatchmanMobile_PostAnimCallback__FP4Moby(Moby *self)
{
    NightWatchmanContent *state = self->state;
    NightWatchmanParams *params = self->params;
    MATRIX4 bone;

    PostAnimCallback__12StateMachineP4Moby(&state->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&state->effects, self);
    MOBY_GetBoneMatrix__FPC4MobyP7MATRIX4Ui(self, &bone, g_nwsElbowJoint);
    Copy3(&state->armPos, (const VEC3 *)&bone.row[3]);
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&state->armDir, &self->matrix, (const VEC3 *)&bone.row[1]);
    Normalize3(&state->armDir, &state->armDir);
    NightWatchmanRoot_UpdateSpotlightPos__FP4Moby(self);
    if (state->cardShown) {
        MATRIX43 m;
        unsigned int color;
        UV offset;
        UV scroll;
        UV uv;

        NightWatchmanRoot_DrawCard__FP4MobyPC7MATRIX4(self, &bone);
        if (state->cardIsNew) {
            AddScaled3(&state->cardStart, &state->armPos, &state->armDir, 0.3f);
            state->cardIsNew = 0;
        } else {
            AddScaled3(&state->cardOffset, &state->armPos, &state->armDir, 0.3f);
            Sub3(&state->cardOffset, &state->cardOffset, &state->cardStart);
        }
        Scale3(&m.row[2], &state->armDir, 0.5f);
        VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&m.row[0], &self->matrix, (const VEC3 *)&bone.row[0]);
        SetLength3(&m.row[0], &m.row[0], 0.3f);
        VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&m.row[1], &self->matrix, (const VEC3 *)&bone.row[2]);
        SetLength3(&m.row[1], &m.row[1], 0.3f);
        Add3(&m.pos, &state->lightPos, &m.row[2]);
        AddScaled3(&m.pos, &m.pos, &state->armDir, 0.3f);
        color = 0x80000000 | (params->blue << 16) | (params->green << 8) | params->red;
        /* Cleared as a whole first; only the second part keeps its zero. */
        memset(&uv, 0, sizeof(uv));
        uv.u = state->scroll;
        scroll = uv;
        offset = scroll;
        if (DRAW_DrawVertices__FPC16DRAW_VertexUVPosUiPC8MATRIX43PC2UVT3UiUiQ216DRAW_ExtMaterial8CullMode(
                D_L01_0026C6EC, D_L01_0026C6E8, &m, &offset, D_L01_002AD478, color, D_L01_003B2598, 2))
        {
            AVec3 pos;
            AVec3 dir;

            FromVec3(&pos, &m.pos);
            SetXYZ(&dir, self->matrix.row[2].x, self->matrix.row[2].y, self->matrix.row[2].z);
            ScaleAdd(&pos, &pos, &dir, 2.0f);
            {
                AMtx mtx;
                AVec3 down;
                MATRIX43 plain;

                AssignMtx(&mtx, &_9AMtxConst$IDENTITY);
                SetXYZ(Row(&mtx, 1), 0.0f, 1.0f, 0.0f);
                SetXYZ(&down, 0.0f, -1.0f, 0.0f);
                CreateMatrixFromFace__14DrawObjManagerRC5AVec3R4AMtx(&down, &mtx);
                pos.y += D_L01_0026C70C;
                Assign(Row(&mtx, 3), &pos);
                ToPlain(&plain, &mtx);
                SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(16, D_L01_0026C714, &plain, 0x3FFFFFFF,
                    D_L01_003B2598, D_L01_0026C710, 0, 0, 1);
            }
        }
    }
}
