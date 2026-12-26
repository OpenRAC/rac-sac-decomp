/* FloatingMine2_UpdateFlashlight__FP4Moby -- 1152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the flashlight of a floating mine on the mine. The first call makes it; the later calls move
 * it and draw the shaft of light, always at the same size. A ray straight down from a point ahead of
 * the mine finds the ground: the farther the ground, the farther back along the mine the shaft is
 * placed. A debug switch also draws the ray and records the nearest and the farthest ground.
 *
 * The retail code writes the second axis of the identity matrix a second time, with the same values,
 * before the matrix is made from the direction. It also stores the moved position in a temporary
 * that is not read. The fourth component of that position comes from values that are never set and
 * is copied into the matrix with the rest.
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

typedef struct FloatingMine2State {
    Flashlight *flashlight;         /* 0x00 */
    unsigned char hasFlashlight;    /* 0x04 */
    VEC3 lightPos;                  /* 0x08 */
} FloatingMine2State;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    FloatingMine2State *state;      /* 0x58 */
} Moby;

typedef struct CollSurfaceInfo {
    int unk_00[8];                  /* 0x00 */
} CollSurfaceInfo;

extern const VEC3 D_L29_002C05E8;
extern const VEC3 D_L29_002BBC40;
extern const FlashlightParams D_L29_0027E3B0;
extern float D_L29_0027E3CC;
extern float D_L29_0027E3D0;
extern float D_L29_0027E3D4;
extern float D_L29_0027E3D8;
extern float D_L29_0027E3DC;
extern float D_L29_0027E3E0;
extern float D_L29_0027E3E4;
extern unsigned char D_L29_0027E3E8;
extern float D_L29_0027E3EC;
extern float D_L29_0027E3F0;
extern float D_L29_003BF020;
extern int D_L29_003BF024;
extern float D_L29_003BF028;
extern int D_L29_003BF02C;
extern unsigned int D_L29_003C6B38;
extern const PMtx _9AMtxConst$IDENTITY;
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX4 *in);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

extern Flashlight *Flashlight_Create__FPC8MATRIX43UiPC16FlashlightParams(const MATRIX43 *m, unsigned int color,
                                                                        const FlashlightParams *params);

extern void Flashlight_UpdateMatrix__FP10FlashlightPC8MATRIX43(Flashlight *light, const MATRIX43 *m);
extern int Flashlight_GetColor__FP10Flashlight(Flashlight *light);

extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *dist, CollSurfaceInfo *info,
    const VEC3 *start, const VEC3 *dir, float length, int flags, int a, int b, unsigned int c);

extern void DEBUGDRAW_DrawLineSegment__FPC4VEC3T0Uib(const VEC3 *a, const VEC3 *b, unsigned int color, int depth);
extern void CreateMatrixFromFace__14DrawObjManagerRC5AVec3R4AMtx(const PVec3 *normal, PMtx *out);
extern PMtx *PostScale__4AMtxRC5AVec3(PMtx *self, const PVec3 *scale);

extern void SanzHotSpotEnqueueCylinder__FifPC8MATRIX43UiUifb16HotSpotBlendMode(int segments, float radius,
    const MATRIX43 *m, unsigned int color, unsigned int texture, float length, int unk, int blend);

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

void FloatingMine2_UpdateFlashlight__FP4Moby(Moby *self)
{
    FloatingMine2State *state = self->state;
    MATRIX43 world;

    VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&world, &self->matrix);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&state->lightPos, &self->matrix, &D_L29_002C05E8);
    VecCopy3(&world.row[3], &state->lightPos);
    if (state->flashlight == 0) {
        state->flashlight = Flashlight_Create__FPC8MATRIX43UiPC16FlashlightParams(&world, 0xFFFF9090, &D_L29_0027E3B0);
    } else {
        VEC3 start;
        VEC3 dir;
        CollSurfaceInfo info;
        float dist;
        float t;

        Flashlight_UpdateMatrix__FP10FlashlightPC8MATRIX43(state->flashlight, &world);
        if (D_L29_003BF024 == 0) {
            D_L29_003BF024 = 1;
            D_L29_003BF020 = D_L29_0027E3D4 - D_L29_0027E3D8;
        }
        if (D_L29_003BF02C == 0) {
            D_L29_003BF028 = D_L29_0027E3DC - D_L29_0027E3E0;
            D_L29_003BF02C = 1;
        }
        VecMulAdd(&start, &world.row[3], (const VEC3 *)&self->matrix.row[2], D_L29_0027E3D0);
        start.y += D_L29_0027E3CC;
        dir = D_L29_002BBC40;
        dist = 0.0f;
        t = 0.0f;
        if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&dist, &info, &start, &dir,
                                                                               D_L29_0027E3E4, 0x28, 0, 0, 0)) {
            if (D_L29_0027E3E8) {
                VEC3 end;

                if (dist < D_L29_0027E3F0)
                    D_L29_0027E3F0 = dist;
                if (dist > D_L29_0027E3EC)
                    D_L29_0027E3EC = dist;
                VecMulAdd(&end, &start, &dir, 5.0f);
                DEBUGDRAW_DrawLineSegment__FPC4VEC3T0Uib(&start, &end, 0xFF00FFFF, 0);
            }
            t = (dist - D_L29_0027E3E0) / D_L29_003BF028;
        }
        {
            PMtx shaft;
            /* Straight down for the matrix of the shaft, then the third axis of the mine: the retail
             * code keeps both in one place. */
            PVec3 direction;
            PVec3 pos;

            CopyMatrix(&shaft, &_9AMtxConst$IDENTITY);
            SetVector(Row(&shaft, 1), 0.0f, 1.0f, 0.0f);
            SetVector(&direction, 0.0f, -1.0f, 0.0f);
            CreateMatrixFromFace__14DrawObjManagerRC5AVec3R4AMtx(&direction, &shaft);
            SetVector(&pos, world.row[3].x, world.row[3].y, world.row[3].z);
            SetVector(&direction, self->matrix.row[2].x, self->matrix.row[2].y, self->matrix.row[2].z);
            MoveAlong(&pos, &direction, D_L29_0027E3D8 + (1.0f - t) * D_L29_003BF020);
            pos.v.y += D_L29_0027E3CC;
            {
                PVec3 scale;

                SetVector(&scale, D_L29_0027E3B0.width, D_L29_0027E3B0.height, D_L29_0027E3B0.length);
                PostScale__4AMtxRC5AVec3(&shaft, &scale);
            }
            shaft.row[3].q = pos.q;
            {
                MATRIX43 out;
                unsigned int color;

                VecCopy3(&out.row[0], &Row(&shaft, 0)->v);
                VecCopy3(Row43(&out, 1), &Row(&shaft, 1)->v);
                VecCopy3(Row43(&out, 2), &Row(&shaft, 2)->v);
                VecCopy3(Row43(&out, 3), &Row(&shaft, 3)->v);
                color = (Flashlight_GetColor__FP10Flashlight(state->flashlight) & 0xFFFFFF) | 0x3F000000;
                SanzHotSpotEnqueueCylinder__FifPC8MATRIX43UiUifb16HotSpotBlendMode(0x15, 1.0f, &out,
                    color,
                    D_L29_003C6B38, D_L29_0027E3E4, 0, 1);
            }
        }
    }
    state->hasFlashlight = 1;
}
