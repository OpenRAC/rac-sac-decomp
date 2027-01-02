/* Lvl02Window_Update__FP4Mobyf -- 740 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Breaks the window when one of its two linked mobies is far enough into its
 * smashing animation: plays the sound, switches to the broken form and throws
 * two kinds of glass particles.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct WindowParams {
    Moby *breakers[2];              /* 0x00 */
    unsigned char playSound;        /* 0x08 */
} WindowParams;

typedef struct GENPAR_SphereVolume {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
    float maxRadius;                /* 0x10 */
    float radiusStep;               /* 0x14 */
} GENPAR_SphereVolume;

typedef struct GENPAR_UVColorRotVelGravConfig {
    char pad_00[0x54];
} GENPAR_UVColorRotVelGravConfig;

extern int D_L04_0028A8E0;
extern int D_L04_0028A8E4;
extern const GENPAR_UVColorRotVelGravConfig D_L04_0028A8E8;

extern float sqrtf(float x);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_ChangeForm__FP4MobyUi(Moby *moby, unsigned int form);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(int system,
    const GENPAR_UVColorRotVelGravConfig *config, const GENPAR_SphereVolume *volume, const VEC3 *velocity, int count, float time, float timeStep);

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = a->x * s;
    out->y = a->y * s;
    out->z = a->z * s;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Normalize(VEC3 *out, const VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367432e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    out->x = v->x * inv;
    out->y = v->y * inv;
    out->z = v->z * inv;
}

#define POS(moby) ((const VEC3 *)&(moby)->matrix.row[3])

void Lvl02Window_Update__FP4Mobyf(Moby *self, float dt)
{
    WindowParams *params = self->params;
    unsigned int i;

    for (i = 0; i < 2; i++) {
        Moby *breaker = params->breakers[i];

        if (breaker != 0 && MOBY_GetMobyAnim__FPC4Moby(breaker) == 9 && MOBY_GetMobyAnimTime__FPC4Moby(breaker) >= 1.0f / 6.0f) {
            VEC3 dir;
            GENPAR_SphereVolume volume;
            VEC3 velocity;

            if (params->playSound)
                SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x07207396, POS(self), 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            MOBY_ChangeForm__FP4MobyUi(self, 0x9F5ECCD1);
            self->flags |= 0x10;
            Copy(&dir, (const VEC3 *)&self->matrix.row[1]);
            AddScaled(&dir, &dir, (const VEC3 *)&self->matrix.row[0], -1.4f);
            Normalize(&dir, &dir);
            Add(&volume.center, POS(self), &dir);
            volume.radius = 0.0f;
            volume.maxRadius = 0.25f;
            volume.radiusStep = (volume.maxRadius - volume.radius) * (1.0f / 2147483648.0f);
            Scale(&velocity, &dir, 10.0f * (1.0f / 50.0f));
            GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(D_L04_0028A8E0, &D_L04_0028A8E8, &volume, &velocity, 20, 0.0f, 0.0f);
            GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(D_L04_0028A8E4, &D_L04_0028A8E8, &volume, &velocity, 20, 0.0f, 0.0f);
        }
    }
}
