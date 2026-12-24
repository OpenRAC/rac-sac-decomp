/* JackFightController_SpawnParticles__FPC4VEC3T0i -- 640 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spreads appear puffs along a segment, each moved a random distance in a random
 * direction. The count is tested twice before the loop, and the emitter also keeps
 * the addresses of its configuration and volume, which are not read back.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct GENPAR_AppearPuffConfig GENPAR_AppearPuffConfig;

/* The point emitters start from. */
typedef struct GENPAR_PointVolume {
    VEC3 center;                /* 0x00 */
} GENPAR_PointVolume;

typedef struct AppearPuffEmitter {
    const GENPAR_AppearPuffConfig *config;  /* 0x00 */
    const GENPAR_PointVolume *volume;       /* 0x04 */
} AppearPuffEmitter;

extern GENPAR_AppearPuffConfig D_L11_00284DF8;
extern int D_L11_00284E38;
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void GENPAR_AppearPuffEmit__FiPC23GENPAR_AppearPuffConfigPC18GENPAR_PointVolumeiff(int system, const GENPAR_AppearPuffConfig *config, const GENPAR_PointVolume *volume, int count, float start, float step);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void RandomDirection(VEC3 *out)
{
    float angle, cosine, sine, ring;

    out->z = rand() * (2.0f * (1.0f / 2147483648.0f)) - 1.0f;
    angle = rand() * (6.2831855f * (1.0f / 2147483648.0f)) - 3.1415927f;
    cosine = cosf(angle);
    sine = SinFromCos(angle, cosine);
    ring = sqrtf(1.0f - out->z * out->z);
    out->x = cosine * ring;
    out->y = sine * ring;
}

/* Moves a point a random distance along a direction. */
static __inline__ void Scatter(VEC3 *point, const VEC3 *dir, float radius)
{
    AddScaled(point, point, dir, rand() * (1.0f / 2147483648.0f) * radius);
}

static __inline__ void EmitPuff(AppearPuffEmitter *emitter, const GENPAR_AppearPuffConfig *config, const GENPAR_PointVolume *volume)
{
    emitter->config = config;
    emitter->volume = volume;
    GENPAR_AppearPuffEmit__FiPC23GENPAR_AppearPuffConfigPC18GENPAR_PointVolumeiff(D_L11_00284E38, config, volume, 1, 0.0f, 0.0f);
}

void JackFightController_SpawnParticles__FPC4VEC3T0i(const VEC3 *start, const VEC3 *line, int count)
{
    int i;

    if (count <= 0)
        return;
    for (i = 0; i < count; i++) {
        GENPAR_PointVolume volume;
        VEC3 dir;
        AppearPuffEmitter emitter;

        AddScaled(&volume.center, start, line, (float)i / (float)count);
        RandomDirection(&dir);
        Scatter(&volume.center, &dir, 0.3f);
        EmitPuff(&emitter, &D_L11_00284DF8, &volume);
    }
}
