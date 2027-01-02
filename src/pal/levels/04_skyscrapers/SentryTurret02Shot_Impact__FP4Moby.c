/* SentryTurret02Shot_Impact__FP4Moby -- 240 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Throws sparks back from the point a turret shot hit and plays the impact
 * sound there.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 direction;                 /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct GENPAR_UVColorRotVelConfig GENPAR_UVColorRotVelConfig;

typedef struct GENPAR_SphereVolume {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
    float maxRadius;                /* 0x10 */
    float radiusStep;               /* 0x14 */
} GENPAR_SphereVolume;

extern int D_L04_0028AC48;
extern GENPAR_UVColorRotVelConfig D_L04_0028AC50;
extern void GENPAR_UVColorRotVelEmit__FiPC26GENPAR_UVColorRotVelConfigPC19GENPAR_SphereVolumePC4VEC3iff(
    int system, const GENPAR_UVColorRotVelConfig *config, const GENPAR_SphereVolume *volume,
    const VEC3 *velocity, int count, float a, float b);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
    const VEC3 *pos, float volume, float pitch, int loop, float a, float b, float c);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
}

static __inline__ void InitSphere(GENPAR_SphereVolume *volume, const VEC3 *center, float radius)
{
    Copy(&volume->center, center);
    volume->radius = 0.0f;
    volume->maxRadius = radius;
    volume->radiusStep = 2.0f * radius * (1.0f / 4294967296.0f);
}

void SentryTurret02Shot_Impact__FP4Moby(Moby *self)
{
    GENPAR_SphereVolume volume;
    VEC3 velocity;

    InitSphere(&volume, &self->pos, 0.15f);
    Scale(&velocity, &self->direction, -2.5f * (1.0f / 25.0f));
    GENPAR_UVColorRotVelEmit__FiPC26GENPAR_UVColorRotVelConfigPC19GENPAR_SphereVolumePC4VEC3iff(
        D_L04_0028AC48, &D_L04_0028AC50, &volume, &velocity, 10, 0.0f, 0.0f);
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x444E0A2E, 0xEE503EEE, &self->pos, 1.0f, 1.0f, 1,
                                                1.0f, 1.0f, 1.0f);
}
