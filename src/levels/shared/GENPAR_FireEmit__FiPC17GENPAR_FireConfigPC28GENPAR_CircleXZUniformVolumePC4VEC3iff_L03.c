/* GENPAR_FireEmit__FiPC17GENPAR_FireConfigPC28GENPAR_CircleXZUniformVolumePC4VEC3iff -- 2016 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits flame particles spread over a flat horizontal ring. They follow the
 * velocity of the caller and rise at a random speed. The second routine updates
 * and draws the particles of the system declared next in the module.
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
    VEC3 front;                             /* 0xC0 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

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

extern int rand(void);
extern float sqrtf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern float cosf(float x);
extern float floorf(float x);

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

static __inline__ unsigned int WithAlpha(unsigned int color, int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

typedef struct GENPAR_FireConfig {
    float minLife;                          /* 0x00 */
    float maxLife;                          /* 0x04 */
    float minSpin;                          /* 0x08 */
    float maxSpin;                          /* 0x0C */
    float size;                             /* 0x10 */
    float pad_14;                           /* 0x14 */
    float minRise;                          /* 0x18 */
    float maxRise;                          /* 0x1C */
    float minPitch;                         /* 0x20 */
    float maxPitch;                         /* 0x24 */
    float lifeScale;                        /* 0x28 */
    float spinScale;                        /* 0x2C */
    float pad_30[2];                        /* 0x30 */
    float riseScale;                        /* 0x38 */
    float pitchScale;                       /* 0x3C */
} GENPAR_FireConfig;

typedef struct GENPAR_CircleXZUniformVolume {
    VEC3 center;                            /* 0x00 */
    float minRadiusSquared;                 /* 0x0C */
    float maxRadiusSquared;                 /* 0x10 */
    float radiusScale;                      /* 0x14 */
} GENPAR_CircleXZUniformVolume;

typedef struct FireParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_FireConfig *config;        /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosYaw, sinYaw;                   /* 0x24 */
    float cosPitch, sinPitch;               /* 0x2C */
} FireParticle;

void GENPAR_FireEmit__FiPC17GENPAR_FireConfigPC28GENPAR_CircleXZUniformVolumePC4VEC3iff(int system, const GENPAR_FireConfig *config, const GENPAR_CircleXZUniformVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float minLife = config->minLife;
    float lifeScale = config->lifeScale;
    float minSpin = config->minSpin;
    float spinScale = config->spinScale;
    float minPitch = config->minPitch;
    float pitchScale = config->pitchScale;
    float minRise = config->minRise;
    float riseScale = config->riseScale;
    float minRadius = volume->minRadiusSquared;
    float radiusScale = volume->radiusScale;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float start = time;
    int count;

    rand();
    while (wanted > 0) {
        FireParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        FireParticle *end, *p;

        if (count == 0) {
            break;
        }
        end = first + count;
        for (p = first; p != end; p++) {
            float random, age, decay, spin, yaw, pitch, cosYaw, sinYaw, cosPitch, sinPitch;
            float velX, velY, velZ, posX, posY, posZ, radius, angle, cosAngle, sinAngle;

            age = 1.0f - start;
            random = (float)rand();
            decay = 1.0f / (minLife + lifeScale * random);
            p->decay = decay;
            random = (float)rand();
            spin = minSpin + spinScale * random;
            velX = velocity->x;
            velY = velocity->y;
            velZ = velocity->z;
            posX = centerX + velX * age;
            posY = centerY + velY * age;
            posZ = centerZ + velZ * age;
            random = (float)rand();
            radius = sqrtf(minRadius + radiusScale * random);
            rand();
            random = (float)rand();
            angle = random * 2.9258362e-09f + -3.1415927f;
            cosAngle = cosf(angle);
            sinAngle = SinFromCos(angle, cosAngle);
            posX += cosAngle * radius;
            posZ += sinAngle * radius;
            random = (float)rand();
            velY += minRise + riseScale * random;
            random = (float)rand();
            yaw = random * 2.9258362e-09f + -3.1415927f;
            random = (float)rand();
            pitch = minPitch + pitchScale * random;
            random = (float)rand();
            pitch *= 1.0f - 2.0f * floorf(random * 4.656613e-10f + 0.5f);
            cosYaw = cosf(yaw);
            sinYaw = SinFromCos(yaw, cosYaw);
            cosPitch = cosf(pitch);
            sinPitch = SinFromCos(pitch, cosPitch);
            p->cosYaw = cosYaw * spin;
            p->sinYaw = sinYaw * spin;
            p->cosPitch = cosPitch;
            p->sinPitch = sinPitch;
            SetVec3(&p->pos, posX, posY, posZ);
            SetVec3(&p->velocity, velX, velY, velZ);
            p->config = config;
            p->life = 1.0f - age * decay;
            start += timeStep;
        }
        wanted -= count;
    }
}

/* One corner of a flame quad in the vertex buffer. */
typedef struct FlameVertex {
    unsigned int uv;                        /* 0x00: two fixed point halves, 0x8000 is 1.0 */
    unsigned int color;                     /* 0x04 */
    float x, y, z;                          /* 0x08 */
} FlameVertex;

typedef struct FlameConfig {
    char pad_00[0x10];
    float size;                             /* 0x10 */
} FlameConfig;

typedef struct FlameParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const FlameConfig *config;              /* 0x10 */
    VEC3 right;                             /* 0x14 */
    VEC3 up;                                /* 0x20 */
    float decay;                            /* 0x2C */
    unsigned int color;                     /* 0x30 */
    float scale;                            /* 0x34 */
} FlameParticle;

static __inline__ void SetFlameVertex(FlameVertex *v, unsigned int uv, unsigned int color, float x, float y, float z)
{
    do {
        v->uv = uv;
        v->color = color;
        v->x = x;
        v->y = y;
        v->z = z;
    } while (0);
}

static int func_L03_175EF8(FlameVertex *vertices, int vertexCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    FlameVertex *v = vertices;
    FlameVertex *vertexEnd = vertices + vertexCount;
    PAR_Group *node;

    for (node = group->next; node != group; node = node->next) {
        FlameParticle *p, *end;

        /* Drop the particles whose quads do not fit in the rest of the buffer. */
        if (vertexEnd - v < node->count * 6) {
            node->count = (vertexEnd - v) / 6;
            if (node->count == 0) continue;
        }
        p = (FlameParticle *)node->data + node->first;
        end = p + node->count;
        do {
            const FlameConfig *config = p->config;
            float life = p->life - p->decay;
            float size, rightX, rightY, rightZ, upX, upY, upZ;
            float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
            unsigned int color;
            unsigned int alpha;

            if (life < 0.0f) {
                end--;
                *p = *end;
                continue;
            }
            p->life = life;
            size = config->size * p->scale;
            rightX = size * p->right.x;
            rightY = size * p->right.y;
            rightZ = size * p->right.z;
            upX = size * p->up.x;
            upY = size * p->up.y;
            upZ = size * p->up.z;
            x0 = p->pos.x - rightX - upX;
            y0 = p->pos.y - rightY - upY;
            z0 = p->pos.z - rightZ - upZ;
            x1 = p->pos.x - rightX + upX;
            y1 = p->pos.y - rightY + upY;
            z1 = p->pos.z - rightZ + upZ;
            x2 = p->pos.x + rightX - upX;
            y2 = p->pos.y + rightY - upY;
            z2 = p->pos.z + rightZ - upZ;
            x3 = p->pos.x + rightX + upX;
            y3 = p->pos.y + rightY + upY;
            z3 = p->pos.z + rightZ + upZ;
            alpha = ((unsigned char *)&p->color)[3];
            alpha = (int)((float)(alpha & 0xFF) * life);
            color = WithAlpha(p->color, alpha);
            do {
                SetFlameVertex(&v[0], 0, color, x0, y0, z0);
                SetFlameVertex(&v[1], 0, color, x0, y0, z0);
                SetFlameVertex(&v[2], 0x80000000, color, x1, y1, z1);
                SetFlameVertex(&v[3], 0x8000, color, x2, y2, z2);
                SetFlameVertex(&v[4], 0x80008000, color, x3, y3, z3);
                SetFlameVertex(&v[5], 0x80008000, color, x3, y3, z3);
            } while (0);
            v += 6;
            p++;
        } while (p != end);
        node->count = end - ((FlameParticle *)node->data + node->first);
    }
    return v - vertices;
}
