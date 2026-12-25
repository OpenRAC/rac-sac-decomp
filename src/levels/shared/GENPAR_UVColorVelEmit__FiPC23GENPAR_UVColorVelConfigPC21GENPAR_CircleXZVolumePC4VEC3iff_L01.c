/* GENPAR_UVColorVelEmit__FiPC23GENPAR_UVColorVelConfigPC21GENPAR_CircleXZVolumePC4VEC3iff -- 3452 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits particles spread over a flat horizontal ring. They follow the velocity
 * of the caller and rise at a random speed. The results of the first random draw
 * and of one more per particle are dropped. The second routine moves and draws
 * the blobs of ink, which splash into a decal, a running drop and drips. Two of
 * its texture coordinates divide zero by the texture size, and the result of the
 * call that plays the sound is not used.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GENPAR_UVColorVelEmit__FiPC23GENPAR_UVColorVelConfigPC21GENPAR_CircleXZVolumePC4VEC3iff_L02.c.
 */

typedef struct { float x, y, z; } VEC3;
extern int rand(void);
extern float sqrtf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern float cosf(float x);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* The sine of an angle of [-pi, pi] whose cosine is known. */
static __inline__ float SinFromCos(float angle, float c)
{
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

typedef struct GENPAR_UVColorVelConfig {
    float minLife;                          /* 0x00 */
    float pad_04;
    float minSize;                          /* 0x08 */
    char pad_0C[0x14];
    float minSpeed;                         /* 0x20 */
    float pad_24;
    float lifeScale;                        /* 0x28 */
    float sizeScale;                        /* 0x2C */
    char pad_30[0x10];
    float speedScale;                       /* 0x40 */
} GENPAR_UVColorVelConfig;

typedef struct GENPAR_CircleXZVolume {
    VEC3 center;                            /* 0x00 */
    float minRadius;                        /* 0x0C */
    float maxRadius;                        /* 0x10 */
    float radiusScale;                      /* 0x14 */
} GENPAR_CircleXZVolume;

typedef struct UVColorVelParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_UVColorVelConfig *config;  /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float size;                             /* 0x24 */
} UVColorVelParticle;

void GENPAR_UVColorVelEmit__FiPC23GENPAR_UVColorVelConfigPC21GENPAR_CircleXZVolumePC4VEC3iff(int system, const GENPAR_UVColorVelConfig *config, const GENPAR_CircleXZVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float minLife = config->minLife;
    float lifeScale = config->lifeScale;
    float minSize = config->minSize;
    float sizeScale = config->sizeScale;
    float minSpeed = config->minSpeed;
    float speedScale = config->speedScale;
    float minRadius = volume->minRadius;
    float radiusScale = volume->radiusScale;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float start = time;
    int count;

    rand();
    while (wanted > 0) {
        UVColorVelParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        UVColorVelParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, rate, decay, size, velX, velY, velZ, posX, posY, posZ;
            float radius, angle, cosAngle, sinAngle;

            age = 1.0f - start;
            random = (float)rand();
            rate = minLife + lifeScale * random;
            decay = 1.0f / rate;
            p->decay = decay;
            random = (float)rand();
            size = minSize + sizeScale * random;
            velX = velocity->x;
            velY = velocity->y;
            velZ = velocity->z;
            posX = centerX + velX * age;
            posY = centerY + velY * age;
            posZ = centerZ + velZ * age;
            random = (float)rand();
            radius = minRadius + radiusScale * random;
            rand();
            random = (float)rand();
            angle = random * 2.9258362e-09f + -3.1415927f;
            cosAngle = cosf(angle);
            sinAngle = SinFromCos(angle, cosAngle);
            posX += cosAngle * radius;
            posZ += sinAngle * radius;
            random = (float)rand();
            velY += minSpeed + speedScale * random;
            p->size = size;
            SetVec3(&p->pos, posX, posY, posZ);
            SetVec3(&p->velocity, velX, velY, velZ);
            p->config = config;
            p->life = 1.0f - age * decay;
            start += timeStep;
        }
        wanted -= count;
    }
}

/* The view of the frame. */
typedef struct DRAW_RenderContext DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    DRAW_RenderContext *render;             /* 0x00 */
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} PAR_UpdateAndTesselateContext;

/* One block of particles; the group itself is the head of the ring. */
typedef struct PAR_Group {
    struct PAR_Group *previous;             /* 0x00 */
    struct PAR_Group *next;                 /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10 */
} PAR_Group;

typedef struct MobyInfo {
    char pad_00[0x3C];
    unsigned int flags;                     /* 0x3C */
} MobyInfo;

typedef struct MobyType {
    char pad_00[0x10];
    MobyInfo *info;                         /* 0x10 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    char pad_0C[4];
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int id;
} SOUND_ASSET_HANDLE;

typedef struct DECAL_CSRampConfig DECAL_CSRampConfig;
typedef struct DECAL_CircleVolume DECAL_CircleVolume;

typedef struct DECAL_CSRampEmitter {
    const DECAL_CSRampConfig *config;       /* 0x00 */
    const DECAL_CircleVolume *volume;       /* 0x04 */
    const VEC3 *pos;                        /* 0x08 */
    const VEC3 *left;                       /* 0x0C */
    const VEC3 *up;                         /* 0x10 */
    int unk_14;                             /* 0x14 */
} DECAL_CSRampEmitter;

typedef struct InkFallConfig {
    float minSpeed;                         /* 0x00 */
    float maxSpeed;                         /* 0x04 */
    float minLength;                        /* 0x08 */
    float maxLength;                        /* 0x0C */
} InkFallConfig;

typedef struct InkFallParticle {
    float life;                             /* 0x00 */
    float decay;                            /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 path;                              /* 0x14 */
    float size;                             /* 0x20 */
    unsigned int color;                     /* 0x24 */
    float spinCosine, spinSine;             /* 0x28 */
} InkFallParticle;

typedef struct InkDripConfig InkDripConfig;

typedef struct InkDripEmitter {
    VEC3 pos;                               /* 0x00 */
    VEC3 dir;                               /* 0x0C */
    int unk_18;                             /* 0x18: passed to the collision test */
    int unk_1C;                             /* 0x1C: passed to the collision test */
    const InkDripConfig *config;            /* 0x20 */
} InkDripEmitter;

typedef struct InkBlobConfig {
    char pad_00[0x1C];
    float gravity;                          /* 0x1C */
    char pad_20[8];
    int minDrips;                           /* 0x28 */
    int maxDrips;                           /* 0x2C */
    const DECAL_CSRampConfig *decal;        /* 0x30 */
    const InkFallConfig *fall;              /* 0x34 */
    const InkDripConfig *drip;              /* 0x38 */
} InkBlobConfig;

typedef struct InkBlobParticle {
    VEC3 pos;                               /* 0x00 */
    VEC3 vel;                               /* 0x0C */
    unsigned int color;                     /* 0x18 */
    float size;                             /* 0x1C */
    float growth;                           /* 0x20 */
    float floorY;                           /* 0x24 */
    float spinCosine, spinSine;             /* 0x28 */
    float tiltCosine, tiltSine;             /* 0x30 */
    float phase;                            /* 0x38: frames until the next test or the impact */
    VEC3 normal;                            /* 0x3C: x is 2 before a hit is known, -2 for a hit without splash */
    VEC3 hit;                               /* 0x48 */
    const InkBlobConfig *config;            /* 0x54 */
} InkBlobParticle;

extern int D_L01_0026D0D0[4];               /* ink particle and decal system handles */
extern DECAL_CircleVolume D_L01_0026D0E0;
extern SOUND_ASSET_HANDLE D_L01_003ACE60;

extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(VEC3 *up, VEC3 *left, const VEC3 *forward, const VEC3 *worldUp);
extern void EmitParticles__FiPC19DECAL_CSRampEmitteriff(int system, const DECAL_CSRampEmitter *emitter, int count, float time, float timeStep);
extern void InkDrip_Emit__FPC14InkDripEmitteri(const InkDripEmitter *emitter, int count);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);

/* rand() goes up to 2^31. */
#define RANDOM_SCALE 4.656613e-10f

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * RANDOM_SCALE);
}

static __inline__ int RandomInt(int range)
{
    return range != 0 ? rand() % range : 0;
}

static __inline__ void VEC_AddScaled(VEC3 *dst, const VEC3 *a, const VEC3 *b, float scale)
{
    dst->x = a->x + b->x * scale;
    dst->y = a->y + b->y * scale;
    dst->z = a->z + b->z * scale;
}

static __inline__ void VEC_Add(VEC3 *dst, const VEC3 *a, const VEC3 *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static __inline__ void VEC_Subtract(VEC3 *dst, const VEC3 *a, const VEC3 *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ void VEC_ScaleTo(VEC3 *dst, const VEC3 *src, float scale)
{
    dst->x = scale * src->x;
    dst->y = scale * src->y;
    dst->z = scale * src->z;
}

static __inline__ void VEC_Copy(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ float VEC_Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void RandomUnit(VEC3 *v)
{
    float angle, c, s, r;

    v->z = rand() * (2.0f * RANDOM_SCALE) - 1.0f;
    angle = rand() * (6.2831855f * RANDOM_SCALE) - 3.1415927f;
    c = cosf(angle);
    s = SinFromCos(angle, c);
    r = sqrtf(1.0f - v->z * v->z);
    v->x = c * r;
    v->y = s * r;
}

/* Takes a particle out of the block by moving an end of the block. */
#define REMOVE_BLOB(p, first, end) \
    if (p == first) { \
        first++; \
        p++; \
    } else { \
        *p = *--end; \
    }

static int func_L01_14CAF8(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    unsigned int width = context->width;
    unsigned int height = context->height;
    PAR_Group *node;

    for (node = group->next; node != group; node = node->next) {
        InkBlobParticle *first = (InkBlobParticle *)node->data + node->first;
        InkBlobParticle *end = first + node->count;
        InkBlobParticle *p = first;

        do {
            const InkBlobConfig *config = p->config;
            float gravity = config->gravity;

            p->vel.y += gravity;
            VEC_Add(&p->pos, &p->pos, &p->vel);
            if (p->pos.y <= p->floorY) {
                REMOVE_BLOB(p, first, end);
                continue;
            }
            p->phase -= 1.0f;
            if (p->normal.x == 2.0f) {
                if (p->phase <= 0.0f) {
                    VEC3 target, dir;
                    CollSurfaceInfo surface;
                    float distance, length;

                    VEC_AddScaled(&target, &p->pos, &p->vel, 4.0f);
                    target.y += gravity * 0.5f * 16.0f;
                    VEC_Subtract(&dir, &target, &p->pos);
                    length = VEC_Length(&dir);
                    VEC_ScaleTo(&dir, &dir, 1.0f / length);
                    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &surface, &p->pos, &dir, length, 0x828, 0, 0, 0)) {
                        p->phase = distance / length * 4.0f;
                        VEC_AddScaled(&p->hit, &p->pos, &dir, distance);
                        VEC_Copy(&p->normal, &surface.normal);
                        if (surface.type == 2 && (surface.moby->type->info->flags & 0x10)) {
                            p->normal.x = -2.0f;
                        }
                    } else {
                        p->phase = 4.0f;
                    }
                }
            } else if (p->phase <= 1.0f) {
                SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L01_003ACE60, &p->hit, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                if (p->normal.x != -2.0f) {
                    if (config->decal != 0) {
                        const DECAL_CSRampConfig *decal = config->decal;

                        {
                            VEC3 up, left, splat, random;
                            DECAL_CSRampEmitter emitter;

                            emitter.config = decal;
                            VEC_AddScaled(&splat, &p->hit, &p->normal, 0.05f);
                            RandomUnit(&random);
                            VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3T2(&up, &left, &p->normal, &random);
                            emitter.volume = &D_L01_0026D0E0;
                            emitter.pos = &splat;
                            emitter.up = &up;
                            emitter.left = &left;
                            emitter.unk_14 = 0;
                            EmitParticles__FiPC19DECAL_CSRampEmitteriff(D_L01_0026D0D0[1], &emitter, 1, 0.0f, 0.0f);
                        }
                    }
                    if (config->fall != 0) {
                        int count;
                        InkFallParticle *drop = PAR_Emit__FPiii(&count, D_L01_0026D0D0[2], 1);

                        if (count != 0) {
                            const InkFallConfig *fall = config->fall;
                            float length, speed, time;

                            drop->color = p->color;
                            drop->life = 1.0f;
                            drop->spinCosine = p->spinCosine;
                            drop->spinSine = p->spinSine;
                            drop->size = p->size;
                            length = RandomRange(fall->minLength, fall->maxLength) + drop->size;
                            VEC_AddScaled(&drop->pos, &p->hit, &p->normal, -drop->size);
                            VEC_ScaleTo(&drop->path, &p->normal, length);
                            speed = RandomRange(fall->minSpeed, fall->maxSpeed);
                            time = length / speed;
                            drop->decay = 1.0f / time;
                        }
                    }
                    if (config->drip != 0) {
                        InkDripEmitter emitter;
                        int minDrips;

                        VEC_Copy(&emitter.pos, &p->hit);
                        VEC_Copy(&emitter.dir, &p->normal);
                        emitter.unk_18 = 0x828;
                        emitter.unk_1C = 0;
                        emitter.config = config->drip;
                        minDrips = config->minDrips;
                        InkDrip_Emit__FPC14InkDripEmitteri(&emitter, minDrips + RandomInt(config->maxDrips - minDrips));
                    }
                }
                REMOVE_BLOB(p, first, end);
                continue;
            }
            {
                float px = p->pos.x;
                float py = p->pos.y;
                float pz = p->pos.z;
                float ds = p->tiltSine;
                float dc = p->tiltCosine;
                float c = p->spinCosine;
                float s = p->spinSine;
                float cosA = dc * c - ds * s;
                float sinA = dc * s + ds * c;
                float size = p->size + p->growth;
                VEC3 pos;

                p->spinCosine = cosA;
                p->spinSine = sinA;
                p->size = size;
                pos.x = px;
                pos.y = py;
                pos.z = pz;
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                    size, size, p->color, cosA, sinA, 0, 0.0f / (float)context->width, (float)width / (float)context->width,
                    0.0f / (float)context->height, (float)height / (float)context->height);
            }
            p++;
        } while (p != end);
        node->count = end - first;
        node->first = first - (InkBlobParticle *)node->data;
    }
    return 0;
}
