/* Lvl07CameraBottom_UpdateFlashlight__FP4Moby -- 692 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the flashlight below a security camera with it, at the height of the floor, and makes it at the
 * first call. At the later calls it draws a cone of light that points down from just above that height.
 * A clock that starts again when it passes one runs too. The retail code also computes a height for the
 * light and replaces it with that of the floor, moves the start of the cone along the forward direction by
 * a distance of zero, stores the moved position in a temporary that it does not read, and writes the
 * second row of an identity matrix again with the values it already has. The fourth component of the start
 * of the cone is computed from values that are never set; it is copied with the others, and nothing reads
 * it.
 */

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

/* The bits of a float in the x component of a vector register, by way of a general register.
   Two statements: the scheduler moves other instructions between them. */
static __inline__ vfreg EeVuFromFloat(float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    return r;
}

/* base + a * s, with the x component of s, through the accumulator. */
static __inline__ vfreg EeVuMAddX(vfreg base, vfreg a, vfreg s)
{
    vfreg r;

    __asm__("vadda.xyzw ACC,$vf0,%1\n\tvmaddx.xyzw %0,%2,%3x" : "=j"(r) : "j"(base), "j"(a), "j"(s));
    return r;
}

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct MATRIX43 { VEC3 row[4]; } MATRIX43;

typedef union PVec3 {
    u128 q;
    VEC3 v;
} PVec3;

typedef struct PMtx {
    PVec3 row[4];                   /* 0x00 */
} PMtx;

static __inline__ PVec3 *Row(const PMtx *self, int i)
{
    return (PVec3 *)&self->row[i];
}

static __inline__ void SetVector(PVec3 *out, float x, float y, float z)
{
    out->v.x = x;
    out->v.y = y;
    out->v.z = z;
}

static __inline__ void CopyMatrix(PMtx *out, const PMtx *in)
{
    u128 r0 = in->row[0].q;
    u128 r1 = in->row[1].q;
    u128 r2 = in->row[2].q;
    u128 r3 = in->row[3].q;

    out->row[0].q = r0;
    out->row[1].q = r1;
    out->row[2].q = r2;
    out->row[3].q = r3;
}

typedef struct Flashlight Flashlight;

typedef struct FlashlightParams {
    int unk_00;                     /* 0x00 */
    float width;                    /* 0x04 */
    float height;                   /* 0x08 */
    float length;                   /* 0x0C */
} FlashlightParams;

typedef struct CameraBottomState {
    char pad_00[8];
    struct Moby *camera;            /* 0x08 */
    Flashlight *flashlight;         /* 0x0C */
    VEC3 lightPos;                  /* 0x10 */
    char pad_1C[4];
    unsigned char hasFlashlight;    /* 0x20 */
    float time;                     /* 0x24 */
} CameraBottomState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    CameraBottomState *state;       /* 0x58 */
} Moby;

extern const VEC3 D_L01_002ACD20;
extern const FlashlightParams D_L01_0026C4F0;
extern float D_L01_0026C5E8;
extern float D_L01_0026C5F0;
extern float D_L01_0026C5EC;
extern unsigned int D_L01_003B24C0;
extern const PMtx _9AMtxConst$IDENTITY;
extern float Lvl07Camera_GetFloorHeight__FP4Moby(struct Moby *camera);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX4 *in);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

extern Flashlight *Flashlight_Create__FPC8MATRIX43UiPC16FlashlightParams(const MATRIX43 *m, unsigned int color,
                                                                        const FlashlightParams *params);

extern void Flashlight_UpdateMatrix__FP10FlashlightPC8MATRIX43(Flashlight *light, const MATRIX43 *m);
extern int Flashlight_GetColor__FP10Flashlight(Flashlight *light);
extern void CreateMatrixFromFace__14DrawObjManagerRC5AVec3R4AMtx(const PVec3 *normal, PMtx *out);

extern void SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(int sides, float radius,
    const MATRIX43 *m, unsigned int color, unsigned int texture, float length, int capped, int flag, int blend);

static __inline__ void VecMulAdd(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void VecCopy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ VEC3 *Row43(MATRIX43 *self, int i)
{
    return &self->row[i];
}

/* self += dir * s */
static __inline__ void MoveAlong(PVec3 *self, const PVec3 *dir, float s)
{
    PVec3 result;

    EeVuStore(&result, EeVuMAddX(EeVuLoad(self), EeVuLoad(dir), EeVuFromFloat(s)));
    EeVuStore(self, EeVuLoad(&result));
}

static __inline__ void VecAddScaled(VEC3 *self, const VEC3 *dir, float s)
{
    VecMulAdd(self, self, dir, s);
}

void Lvl07CameraBottom_UpdateFlashlight__FP4Moby(Moby *self)
{
    CameraBottomState *state = self->state;
    MATRIX43 world;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&state->lightPos, &self->matrix, &D_L01_002ACD20);
    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&world, &self->matrix);
    VecAddScaled(&world.row[3], &world.row[2], 2.5f);
    world.row[3].y = Lvl07Camera_GetFloorHeight__FP4Moby(state->camera);
    if (state->flashlight == 0) {
        state->flashlight = Flashlight_Create__FPC8MATRIX43UiPC16FlashlightParams(&world, 0xCCCCCCCC, &D_L01_0026C4F0);
    } else {
        PVec3 pos;
        PVec3 forward;

        Flashlight_UpdateMatrix__FP10FlashlightPC8MATRIX43(state->flashlight, &world);
        SetVector(&pos, world.row[3].x, world.row[3].y, world.row[3].z);
        SetVector(&forward, self->matrix.row[2].x, self->matrix.row[2].y, self->matrix.row[2].z);
        MoveAlong(&pos, &forward, 0.0f);
        {
            PVec3 down;
            PMtx cone;

            CopyMatrix(&cone, &_9AMtxConst$IDENTITY);
            SetVector(Row(&cone, 1), 0.0f, 1.0f, 0.0f);
            SetVector(&down, 0.0f, -1.0f, 0.0f);
            CreateMatrixFromFace__14DrawObjManagerRC5AVec3R4AMtx(&down, &cone);
            pos.v.y += D_L01_0026C5E8;
            cone.row[3].q = pos.q;
            {
                MATRIX43 out;
                unsigned int color;

                VecCopy3(&out.row[0], &Row(&cone, 0)->v);
                VecCopy3(Row43(&out, 1), &Row(&cone, 1)->v);
                VecCopy3(Row43(&out, 2), &Row(&cone, 2)->v);
                VecCopy3(Row43(&out, 3), &Row(&cone, 3)->v);
                color = (Flashlight_GetColor__FP10Flashlight(state->flashlight) & 0xFFFFFF) | 0x3F000000;
                SanzHotSpotEnqueueCone__FifPC8MATRIX43UiUifbT616HotSpotBlendMode(0x10, D_L01_0026C5F0, &out, color,
                    D_L01_003B24C0, D_L01_0026C5EC, 0, 0, 1);
            }
        }
    }
    state->hasFlashlight = 1;
    state->time += 1.0f / 50.0f;
    if (state->time > 1.0f)
        state->time -= 1.0f;
}
