/* SnowEffects_UpdateSnow__FPC4VEC3 -- 640 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Emits falling snow in a flat rectangle ahead of the camera, moved along by the
 * given velocity and drifting back towards the camera.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct CameraMatrix {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 up;                        /* 0x10 */
    float pad_1C;
    VEC3 forward;                   /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
} CameraMatrix;

typedef struct GENPAR_RectangleVolume {
    VEC3 sideA;                     /* 0x00 */
    VEC3 sideB;                     /* 0x0C */
    VEC3 normal;                    /* 0x18 */
    VEC3 center;                    /* 0x24 */
} GENPAR_RectangleVolume;

typedef struct GENPAR_SnowConfig GENPAR_SnowConfig;

typedef struct SnowEmitter {
    const GENPAR_SnowConfig *config;        /* 0x00 */
    const GENPAR_RectangleVolume *volume;   /* 0x04 */
    const VEC3 *velocity;                   /* 0x08 */
} SnowEmitter;

extern const VEC3 G_LeftVector;
extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;
extern const GENPAR_SnowConfig D_L08_001F08D8;
extern int D_L08_001F08C0;
extern float D_L08_001F08D0;

extern CameraMatrix *CAMDRIVER_GetWorldMatrix__Fv(void);
extern float sqrtf(float x);
extern float floorf(float x);
extern void GENPAR_SnowEmit__FiPC17GENPAR_SnowConfigPC22GENPAR_RectangleVolumePC4VEC3iff(
    int system, const GENPAR_SnowConfig *config, const GENPAR_RectangleVolume *volume, const VEC3 *velocity,
    int wanted, float start, float step);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *v, const VEC3 *dir, float scale)
{
    out->x = v->x + dir->x * scale;
    out->y = v->y + dir->y * scale;
    out->z = v->z + dir->z * scale;
}

static __inline__ void VEC2_Normalize(VEC2 *v)
{
    float scale = 1.0f / sqrtf(v->x * v->x + v->y * v->y);

    v->x = scale * v->x;
    v->y = scale * v->y;
}

/* Emits the whole particles due this frame and keeps the fraction. */
static __inline__ void EmitAtRate(int system, const SnowEmitter *emitter, float *time, float rate)
{
    float step = rate != 0.0f ? 1.0f / rate : 0.0f;
    float start = *time;
    float total = start + rate;
    float count = floorf(total);

    if (count > 0.0f) {
        GENPAR_SnowEmit__FiPC17GENPAR_SnowConfigPC22GENPAR_RectangleVolumePC4VEC3iff(
            system, emitter->config, emitter->volume, emitter->velocity, (int)count, (1.0f - start) * step, step);
        *time = total - count;
    } else {
        *time = total;
    }
}

void SnowEffects_UpdateSnow__FPC4VEC3(const VEC3 *velocity)
{
    const CameraMatrix *camera = CAMDRIVER_GetWorldMatrix__Fv();

    if (camera != 0) {
        VEC2 heading;
        GENPAR_RectangleVolume volume;
        SnowEmitter emitter;
        VEC3 drift;

        heading.x = camera->forward.x;
        heading.y = camera->forward.z;
        VEC2_Normalize(&heading);
        VEC_Copy(&volume.center, &camera->pos);
        volume.center.x += heading.x * 10.0f;
        volume.center.y += 1.5f;
        volume.center.z += heading.y * 10.0f;
        VEC_AddScaled(&volume.center, &volume.center, velocity, 7.0f);
        VEC_Scale(&volume.sideA, &G_LeftVector, 15.0f);
        VEC_Scale(&volume.sideB, &G_AtVector, 8.0f);
        VEC_Copy(&volume.normal, &G_UpVector);
        emitter.config = &D_L08_001F08D8;
        emitter.velocity = &drift;
        emitter.volume = &volume;
        drift.x = heading.x * -(10.0f * (1.0f / 25.0f));
        drift.y = 0.0f;
        drift.z = heading.y * -(10.0f * (1.0f / 25.0f));
        EmitAtRate(D_L08_001F08C0, &emitter, &D_L08_001F08D0, 1600.0f * (1.0f / 25.0f));
    }
}
