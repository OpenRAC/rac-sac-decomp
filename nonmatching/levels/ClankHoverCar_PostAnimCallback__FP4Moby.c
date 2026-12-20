/* ClankHoverCar_PostAnimCallback__FP4Moby -- 2448 bytes. LEVEL26.REL 0x0B9768 (1 placement).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0x5C; 112 of 612 words differ.
 * The attempt is eight bytes shorter than retail in the streak block, which
 * shifts the skip branch. Beyond that there is a broad register allocation
 * difference (the velocity pointer and jet handle land in different
 * callee-saved registers, the dust loop uses shifted float registers) plus
 * scheduling differences in spills, the streak zero constant and the order
 * of global handle loads.
 *
 * Post-animation callback for the hover car: builds cone volumes from bone
 * matrices to emit jet and dust particles, draws two rotated glow cards,
 * emits camera-space streak particles, then chains to the generic hover
 * vehicle callback.
 *
 * Reopen by first changing the order of the global handle loads and the
 * placement of the zero constant in the streak block, which is where the
 * attempt is short. Then declare the velocity pointer before the jet
 * emitter so it can land in the other callee-saved register, and compare
 * the diff after each change.
 */
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[16]; } MATRIX4;
typedef struct MATRIX43 { float m[12]; } MATRIX43;

typedef struct GENPAR_ConeVolume {
    VEC3 axis;          /* 0x00 */
    VEC3 up;            /* 0x0C */
    VEC3 side;          /* 0x18 */
    VEC3 pos;           /* 0x24 */
    float angleMax;     /* 0x30 */
    float minimum;      /* 0x34 */
    float lengthMax;    /* 0x38 */
    float yawMin;       /* 0x3C */
    float yawMax;       /* 0x40 */
    float lengthScale;  /* 0x44 */
    float angleScale;   /* 0x48 */
    float yawScale;     /* 0x4C */
} GENPAR_ConeVolume;

typedef struct ConeEmitter {
    const void *config;             /* 0x0 */
    const GENPAR_ConeVolume *cone;  /* 0x4 */
    const VEC3 *vel;                /* 0x8 */
} ConeEmitter;

typedef struct GCSPAR_StreckBoxEmitter {
    VEC3 lo;            /* 0x00 */
    VEC3 hi;            /* 0x0C */
    MATRIX43 *dst;      /* 0x18 */
    const void *aux;    /* 0x1C */
} GCSPAR_StreckBoxEmitter;

typedef struct HoverCarVars {
    char pad_00[0x44];
    VEC3 vel;           /* 0x44 */
    char pad_50[0x24];
    int flags;          /* 0x74 */
    char pad_78[0x7C];
    int state;          /* 0xF4 */
    char pad_F8[0xF0];
    float jetAcc;       /* 0x1E8 */
    float dustAcc[2];   /* 0x1EC */
    float streckAcc;    /* 0x1F4 */
    char pad_1F8[0xC];
    char effects[4];    /* 0x204 */
} HoverCarVars;

typedef struct Moby {
    char pad_00[0x58];
    HoverCarVars *vars; /* 0x58 */
} Moby;

extern VEC3 D_L26_00236CD8;
extern int D_L26_00203600;
extern char D_L26_002036A8[];
extern VEC3 D_L26_00236CE8;
extern int g_ParticleTextureHandles[];
extern char D_L26_00203730[];
extern char D_L26_002036E8[];
extern VEC3 D_L26_00236D28[2];
extern int D_L26_00203604;
extern VEC3 D_L26_00236D18;
extern int D_L26_00203608;
extern VEC3 D_L26_00236CF8;
extern VEC3 D_L26_00236D08;
extern MATRIX4 g_cam_worldMat;
extern MATRIX43 g_identityMatrix43;
extern char D_L26_00203778[];

extern float sqrtf(float);
extern float floorf(float);
extern int rand(void);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(Moby *, MATRIX4 *, unsigned int, int, int);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *, const MATRIX4 *, const VEC3 *);
extern void GENPAR_HoverCarJetEmit__FiPC24GENPAR_HoverCarJetConfigPC17GENPAR_ConeVolumePC4VEC3iff(int, const void *, const GENPAR_ConeVolume *, const VEC3 *, int, float, float);
extern void GENPAR_HoverCarDustEmit__FiPC25GENPAR_HoverCarDustConfigPC17GENPAR_ConeVolumePC4VEC3iff(int, const void *, const GENPAR_ConeVolume *, const VEC3 *, int, float, float);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(void *, Moby *);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int, int, int, int, int, int, int, int, int, int);
extern void DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(const VEC3 *, const VEC3 *, unsigned int, float, float, unsigned int, float);
extern void GCSPAR_StreckSetDragMotion__FRC4VEC3(const VEC3 *);
extern void EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(int, const GCSPAR_StreckBoxEmitter *, int, float, float);
extern void ClankVehicleHover_PostAnimCallback__FP4Moby(Moby *);

#define JET_RATE 3.00000024f
#define STRECK_RATE 20.0000019f

static inline float VecLength(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void VecNormalize(VEC3 *out, const VEC3 *v)
{
    float inv = 1.0f / VecLength(v);

    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

static inline void VecNormalizeNegate(VEC3 *out, const VEC3 *v)
{
    float inv = 1.0f / VecLength(v);

    out->x = -(inv * v->x);
    out->y = -(inv * v->y);
    out->z = -(inv * v->z);
}

static inline void VecAddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static inline void VecCopy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void BoxFromCenter(GCSPAR_StreckBoxEmitter *box, const VEC3 *center, const VEC3 *half)
{
    box->lo.x = center->x - half->x;
    box->lo.y = center->y - half->y;
    box->lo.z = center->z - half->z;
    box->hi.x = center->x + half->x;
    box->hi.y = center->y + half->y;
    box->hi.z = center->z + half->z;
}

void ClankHoverCar_PostAnimCallback__FP4Moby(Moby *self)
{
    HoverCarVars *vars = self->vars;

    if (vars->state != 8) {
        MATRIX4 mat;
        GENPAR_ConeVolume cone;
        ConeEmitter jet;
        VEC3 cardPos;
        MATRIX4 mat2;
        GENPAR_ConeVolume cone2;
        ConeEmitter dust;
        GCSPAR_StreckBoxEmitter box;
        MATRIX43 dst;
        float inv;
        float acc;
        float total;
        float n;
        float rate;
        int handle;
        unsigned int mat0;
        unsigned int mat1;
        int i;
        float *pacc;
        const VEC3 *offset;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &mat, 6, 1, 0);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&cone.pos, &mat, &D_L26_00236CD8);
        VecAddScaled(&cone.pos, &vars->vel, -2.0f);

        VecNormalizeNegate(&cone.side, (const VEC3 *)&mat.m[0]);
        VecNormalize(&cone.up, (const VEC3 *)&mat.m[4]);
        VecNormalize(&cone.axis, (const VEC3 *)&mat.m[8]);

        cone.angleMax = 0.52359879f;
        cone.minimum = 0.0f;
        cone.lengthMax = 0.0f;
        cone.yawMin = -3.14159274f;
        cone.yawMax = 3.14159274f;
        cone.lengthScale = (cone.lengthMax - cone.minimum) * 4.65661287e-10f;
        cone.angleScale = (cone.angleMax - cone.minimum) * 4.65661287e-10f;
        cone.yawScale = (cone.yawMax - cone.yawMin) * 4.65661287e-10f;
        jet.config = D_L26_002036A8;
        jet.cone = &cone;
        jet.vel = &vars->vel;

        handle = D_L26_00203600;
        if (JET_RATE != 0.0f)
            inv = 1.0f / JET_RATE;
        else
            inv = 0.0f;
        acc = vars->jetAcc;
        total = acc + JET_RATE;
        n = floorf(total);
        if (n > 0.0f) {
            GENPAR_HoverCarJetEmit__FiPC24GENPAR_HoverCarJetConfigPC17GENPAR_ConeVolumePC4VEC3iff(
                handle, jet.config, jet.cone, jet.vel, (int)n,
                (1.0f - acc) * inv, inv);
            vars->jetAcc = total - n;
        } else {
            vars->jetAcc = total;
        }

        PostAnimCallback__21EffectCallbackManagerP4Moby(vars->effects, self);

        mat0 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            15, g_ParticleTextureHandles[18], 0, 0, 0, 1, 0, 2, 10, 0);
        mat1 = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, g_ParticleTextureHandles[18], 0, 0, 0, 1, 0, 2, 10, 0);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&cardPos, &mat, &D_L26_00236CE8);
        DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(&cardPos, &cone.side, mat0, 0.200000003f, 0.200000003f, 0xFFFF7F7F,
            (float)rand() * 4.65661287e-10f * 6.28318548f + -3.14159274f);
        DRAW_DrawRotatedCardWithNormal__FPC4VEC3T0UiffUif(&cardPos, &cone.side, mat1, 0.100000001f, 0.100000001f, 0xFFFF0000,
            (float)rand() * 4.65661287e-10f * 6.28318548f + -3.14159274f);

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &mat2, 1, 1, 0);
        VecNormalizeNegate(&cone2.side, (const VEC3 *)&mat2.m[0]);
        VecNormalize(&cone2.up, (const VEC3 *)&mat2.m[4]);
        VecNormalize(&cone2.axis, (const VEC3 *)&mat2.m[8]);

        cone2.angleMax = 0.174532935f;
        cone2.minimum = 0.0f;
        cone2.lengthMax = 0.300000012f;
        cone2.yawMin = 1.57079637f;
        cone2.yawMax = 4.71238899f;
        cone2.lengthScale = (cone2.lengthMax - cone2.minimum) * 4.65661287e-10f;
        cone2.angleScale = (cone2.angleMax - cone2.minimum) * 4.65661287e-10f;
        cone2.yawScale = (cone2.yawMax - cone2.yawMin) * 4.65661287e-10f;
        if (vars->flags & 8) {
            rate = 10.000001f;
            dust.config = D_L26_00203730;
        } else {
            rate = 3.00000024f;
            dust.config = D_L26_002036E8;
        }
        dust.cone = &cone2;
        dust.vel = &vars->vel;

        pacc = vars->dustAcc;
        offset = D_L26_00236D28;
        for (i = 0; i < 2; i++) {
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&cone2.pos, &mat2, offset);
            VecAddScaled(&cone2.pos, &vars->vel, -2.0f);
            handle = D_L26_00203604;
            if (rate != 0.0f)
                inv = 1.0f / rate;
            else
                inv = 0.0f;
            acc = *pacc;
            total = acc + rate;
            n = floorf(total);
            if (n > 0.0f) {
                GENPAR_HoverCarDustEmit__FiPC25GENPAR_HoverCarDustConfigPC17GENPAR_ConeVolumePC4VEC3iff(
                    handle, dust.config, dust.cone, dust.vel, (int)n, (1.0f - acc) * inv, inv);
                *pacc = total - n;
            } else {
                *pacc = total;
            }
            pacc++;
            offset++;
        }

        if (STRECK_RATE != 0.0f)
            inv = 1.0f / STRECK_RATE;
        else
            inv = 0.0f;
        GCSPAR_StreckSetDragMotion__FRC4VEC3(&D_L26_00236D18);
        handle = D_L26_00203608;
        BoxFromCenter(&box, &D_L26_00236CF8, &D_L26_00236D08);
        dst = g_identityMatrix43;
        VecCopy((VEC3 *)&dst.m[9], (const VEC3 *)&g_cam_worldMat.m[12]);
        box.dst = &dst;
        box.aux = D_L26_00203778;
        acc = vars->streckAcc;
        total = acc + STRECK_RATE;
        n = floorf(total);
        if (n > 0.0f) {
            EmitParticles__FiPC23GCSPAR_StreckBoxEmitteriff(handle, &box, (int)n, (1.0f - acc) * inv, inv);
            vars->streckAcc = total - n;
        } else {
            vars->streckAcc = total;
        }
    }
    ClankVehicleHover_PostAnimCallback__FP4Moby(self);
}
