/* ZillaBotBeam_Draw__FPC4VEC3T0b -- 772 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the giant robot's beam between two points: starts its lines on first use,
 * moves their ends, and throws impact decals where the beam hits.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Line_Group Line_Group;
typedef struct Line_Params Line_Params;
typedef struct DECAL_CSRampConfig DECAL_CSRampConfig;
typedef struct DRAW_RenderContext DRAW_RenderContext;

typedef struct DECAL_CircleVolume {
    float innerRadius;              /* 0x00 */
    float outerRadius;              /* 0x04 */
    float areaMin;                  /* 0x08 */
    float areaRange;                /* 0x0C */
} DECAL_CircleVolume;

typedef struct DECAL_CSUVRampEmitter {
    const DECAL_CSRampConfig *config;   /* 0x00 */
    const DECAL_CircleVolume *ring; /* 0x04 */
    const VEC3 *center;             /* 0x08 */
    const VEC3 *axisX;              /* 0x0C */
    const VEC3 *axisY;              /* 0x10 */
    const void *parent;             /* 0x14 */
    float u0;                       /* 0x18 */
    float u1;                       /* 0x1C */
    float v0;                       /* 0x20 */
    float v1;                       /* 0x24 */
} DECAL_CSUVRampEmitter;

extern unsigned char D_L05_00203AAC;
extern VEC3 D_L05_00338D30;
extern VEC3 D_L05_00338D40;
extern int D_L05_00203A90;
extern int D_L05_00203A94;
extern int D_L05_00203A98;
extern int D_L05_00203A9C;
extern int D_L05_00203AA0;
extern int D_L05_00203AA4;
extern int D_L05_00203AA8;
extern Line_Group D_L05_00338BB0;
extern Line_Group D_L05_00338C10;
extern Line_Group D_L05_00338C70;
extern Line_Group D_L05_00338CD0;
extern const Line_Params D_L05_00239408;
extern const Line_Params D_L05_00239420;
extern const Line_Params D_L05_00239438;
extern const Line_Params D_L05_00239450;
extern DECAL_CSRampConfig D_L05_00203B20;
extern DECAL_CSRampConfig D_L05_00203C40;
extern DECAL_CSRampConfig D_L05_00203CF0;
extern const VEC3 G_UpVector;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern void Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(Line_Group *group, int system,
                                                                const VEC3 *start,
                                                                const VEC3 *end,
                                                                const Line_Params *params);
extern void DECAL_VolumeRefresh__FP18DECAL_CircleVolume(DECAL_CircleVolume *volume);
extern void DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(DECAL_CSRampConfig *config);
extern void EmitParticles__FiPC21DECAL_CSUVRampEmitteriff(int system,
                                                          const DECAL_CSUVRampEmitter *emitter,
                                                          int count, float age, float step);
extern void D_L05_000E6F88(const DRAW_RenderContext *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
    void (*callback)(const DRAW_RenderContext *context, void *data), void *data,
    unsigned int flags);

static __inline__ float RandomUnit(void)
{
    return rand() * 4.656613e-10f;
}

static __inline__ void VEC_Set(VEC3 *dst, float x, float y, float z)
{
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static __inline__ void VEC_Copy(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void VEC_Cross(VEC3 *dst, const VEC3 *a, const VEC3 *b)
{
    VEC_Set(dst, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z,
            a->x * b->y - a->y * b->x);
}

void ZillaBotBeam_Draw__FPC4VEC3T0b(const VEC3 *start, const VEC3 *end, int impact)
{
    if (!D_L05_00203AAC) {
        Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(
            &D_L05_00338C70, D_L05_00203A98, &D_L05_00338D30, &D_L05_00338D40, &D_L05_00239420);
        Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(
            &D_L05_00338BB0, D_L05_00203A90, &D_L05_00338D30, &D_L05_00338D40, &D_L05_00239408);
        Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(
            &D_L05_00338C10, D_L05_00203A94, &D_L05_00338D30, &D_L05_00338D40, &D_L05_00239438);
        Line_Start__FP10Line_GroupiPC4VEC3T2PC11Line_Params(
            &D_L05_00338CD0, D_L05_00203A9C, &D_L05_00338D30, &D_L05_00338D40, &D_L05_00239450);
        D_L05_00203AAC = 1;
    }
    VEC_Copy(&D_L05_00338D30, start);
    VEC_Copy(&D_L05_00338D40, end);
    D_L05_00338D40.y += 0.25f;

    if (impact) {
        DECAL_CircleVolume volume;
        VEC3 axisY;
        VEC3 axisX;
        DECAL_CSUVRampEmitter emitter;
        float angle;

        volume.innerRadius = 0.0f;
        volume.outerRadius = 0.1f;
        DECAL_VolumeRefresh__FP18DECAL_CircleVolume(&volume);

        axisY.y = 0.0f;
        angle = RandomUnit() * 2.0f * 3.1415927f;
        axisY.x = cosf(angle);
        axisY.z = sinf(angle);
        VEC_Cross(&axisX, &axisY, &G_UpVector);

        emitter.config = &D_L05_00203B20;
        emitter.axisX = &axisX;
        emitter.axisY = &axisY;
        emitter.parent = 0;
        emitter.u0 = emitter.u1 = 0.0f;
        emitter.v0 = emitter.v1 = 32768.0f;
        emitter.center = &D_L05_00338D40;
        emitter.ring = &volume;
        EmitParticles__FiPC21DECAL_CSUVRampEmitteriff(D_L05_00203AA0, &emitter, 1, 0.0f, 0.0f);
        emitter.config = &D_L05_00203C40;
        EmitParticles__FiPC21DECAL_CSUVRampEmitteriff(D_L05_00203AA4, &emitter, 1, 0.0f, 0.0f);
        emitter.config = &D_L05_00203CF0;
        EmitParticles__FiPC21DECAL_CSUVRampEmitteriff(D_L05_00203AA8, &emitter, 1, 0.0f, 0.0f);

        DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(&D_L05_00203B20);
        DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(&D_L05_00203C40);
        DECAL_ConfigRefresh__FP18DECAL_CSRampConfig(&D_L05_00203CF0);
    }
    DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(D_L05_000E6F88, 0, 0);
}
