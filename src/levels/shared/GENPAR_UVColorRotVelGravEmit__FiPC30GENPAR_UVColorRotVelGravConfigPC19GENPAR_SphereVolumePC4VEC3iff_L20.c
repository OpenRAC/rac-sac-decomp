/* GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff -- 3236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits particles that are thrown out of a sphere: each one starts at a random place of the sphere, follows the given
 * velocity plus a push away from the center, falls with the gravity of the configuration and turns at a random speed.
 * In most levels the routine that moves and draws the particle system declared next follows.
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[4][4];                       /* 0x40 */
    char pad_80[0x40];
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

extern float floorf(float value);
extern float cosf(float value);
extern float atan2f(float y, float x);
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern unsigned int *PAR_GetSystemMaterialFormat__Fi(int index);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float angle, int unused, float u0, float u1, float v0, float v1);

/* rand() goes up to 2^31. */

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

typedef struct GENPAR_UVColorRotVelGravConfig {
    float lifetime;                         /* 0x00 */
    float pad_04;
    float size;                             /* 0x08 */
    char pad_0C[0x14];
    float speed;                            /* 0x20 */
    char pad_24[4];
    float spin;                             /* 0x28 */
    char pad_2C[4];
    float gravity;                          /* 0x30 */
    float lifetimeStep;                     /* 0x34 */
    float sizeStep;                         /* 0x38 */
    char pad_3C[0x10];
    float speedStep;                        /* 0x4C */
    float spinStep;                         /* 0x50 */
} GENPAR_UVColorRotVelGravConfig;

typedef struct GENPAR_SphereVolume {
    VEC3 center;                            /* 0x00 */
    float radius;                           /* 0x0C */
    float pad_10;
    float radiusStep;                       /* 0x14 */
} GENPAR_SphereVolume;

typedef struct UVColorRotVelGravParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_UVColorRotVelGravConfig *config; /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosA;                             /* 0x24 */
    float sinA;                             /* 0x28 */
    float cosStep;                          /* 0x2C */
    float sinStep;                          /* 0x30 */
} UVColorRotVelGravParticle;

void GENPAR_UVColorRotVelGravEmit__FiPC30GENPAR_UVColorRotVelGravConfigPC19GENPAR_SphereVolumePC4VEC3iff(int system,
    const GENPAR_UVColorRotVelGravConfig *config, const GENPAR_SphereVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float lifetime = config->lifetime;
    float lifetimeStep = config->lifetimeStep;
    float size = config->size;
    float sizeStep = config->sizeStep;
    float spin = config->spin;
    float spinStep = config->spinStep;
    float speed = config->speed;
    float speedStep = config->speedStep;
    float radius = volume->radius;
    float radiusStep = volume->radiusStep;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float now = time;
    int count;

    rand();
    while (wanted > 0) {
        UVColorRotVelGravParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        UVColorRotVelGravParticle *end;
        UVColorRotVelGravParticle *p;

        if (count == 0)
            break;
        end = first + count;
        for (p = first; p != end; p++) {
            VEC3 *v = &p->velocity;
            float r, decay, scale, age, vx, vy, vz, x, y, z, push;
            float dist, theta, cosT, sinT, sinP, dirX, dirY, dirZ;
            float heading, spinAngle, cosH, sinH, cosS, sinS;

            r = rand();
            age = 1.0f - now;
            decay = 1.0f / (lifetime + lifetimeStep * r);
            p->decay = decay;
            r = rand();
            scale = size + sizeStep * r;
            vx = velocity->x;
            vy = velocity->y;
            vz = velocity->z;
            x = centerX + vx * age;
            y = centerY + vy * age;
            z = centerZ + vz * age;
            vy += config->gravity * age;

            /* A random direction around the center, at a random distance. */
            r = rand();
            dist = radius + radiusStep * r;
            r = rand();
            dirZ = -1.0f + (2.0f * 4.6566128730773926e-10f) * r;
            r = rand();
            theta = -3.14159265f + (6.2831853f * 4.6566128730773926e-10f) * r;
            cosT = cosf(theta);
            sinT = SinFromCos(theta, cosT);
            sinP = sqrtf(1.0f - dirZ * dirZ);
            dirX = cosT * sinP;
            dirY = sinT * sinP;
            x += dirX * dist;
            y += dirY * dist;
            z += dirZ * dist;
            r = rand();
            push = speed + speedStep * r;
            vx += dirX * push;
            vy += dirY * push;
            vz += dirZ * push;

            r = rand();
            heading = -3.14159265f + (6.2831853f * 4.6566128730773926e-10f) * r;
            r = rand();
            spinAngle = spin + spinStep * r;
            r = rand();
            r = floorf(r * 4.6566128730773926e-10f + 0.5f);
            spinAngle *= 1.0f - 2.0f * r;
            cosH = cosf(heading);
            sinH = SinFromCos(heading, cosH);
            cosS = cosf(spinAngle);
            sinS = SinFromCos(spinAngle, cosS);
            p->cosA = cosH * scale;
            p->sinA = sinH * scale;
            p->cosStep = cosS;
            p->sinStep = sinS;
            p->pos.x = x;
            p->pos.y = y;
            p->pos.z = z;
            v->x = vx;
            v->y = vy;
            v->z = vz;
            p->config = config;
            p->life = 1.0f - age * decay;
            now += timeStep;
        }
        wanted -= count;
    }
}

/* The particle systems that follow the emitter in the original file, one per level. */
typedef struct SparkFormat {
    unsigned int f0 : 10;
    unsigned int blend : 4;
    unsigned int f14 : 18;
} SparkFormat;

typedef struct SparkParticle {
    float life;                             /* 0x00 */
    float decay;                            /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 velocity;                          /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float height;                           /* 0x24 */
    float gravity;                          /* 0x28 */
    float width;                            /* 0x2C */
    float floorY;                           /* 0x30 */
} SparkParticle;

/* The angle brought back between minus pi and pi. */
static __inline__ float WrapAngle(float angle)
{
    float offset, turns;

    if (angle >= 0.0f)
        offset = 3.1415927f;
    else
        offset = -3.1415927f;
    angle += offset;
    turns = angle / 6.2831855f;
    turns = (int)turns * 6.2831855f;
    angle -= turns;
    return angle - offset;
}

/* Packs color channels held in integers. */
static __inline__ unsigned int PackChannels(unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha)
{
    unsigned int color = alpha << 24;

    color |= blue << 16;
    color |= green << 8;
    color |= red;
    return color;
}

static int func_L20_0F9790(void *unused, int unusedCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render = context->render;
    unsigned int size = context->width | (context->height << 16);
    float v00, v01, v02, v10, v11, v12;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    v00 = render->view[0][0];
    v01 = render->view[0][1];
    v02 = render->view[0][2];
    v10 = render->view[1][0];
    v11 = render->view[1][1];
    v12 = render->view[1][2];
    limitX = render->limitX;
    limitY = render->limitY;
    scaleX = render->scaleX;
    scaleY = render->scaleY;
    m00 = render->m[0][0];
    m01 = render->m[0][1];
    m03 = render->m[0][3];
    m10 = render->m[1][0];
    m11 = render->m[1][1];
    m13 = render->m[1][3];
    m20 = render->m[2][0];
    m21 = render->m[2][1];
    m23 = render->m[2][3];
    m30 = render->m[3][0];
    m31 = render->m[3][1];
    m33 = render->m[3][3];
    ((SparkFormat *)PAR_GetSystemMaterialFormat__Fi(group->system))->blend = 3;
    for (node = group->next; node != group; node = node->next) {
        SparkParticle *first = (SparkParticle *)node->data + node->first;
        SparkParticle *end = first + node->count;
        SparkParticle *p = first;

        do {
            float life = p->life;
            float vx, vy, vz, px, py, pz, floorY, speed, length, scale, dotX, dotY, cosA, sinA, width, height;
            float x, y, w, inv, halfW, halfH, cosX, sinX, sinY, cosY, extentX, extentY;

            if (life < 0.0f) {
                if (p == first) {
                    first++;
                } else {
                    *p = *--end;
                    continue;
                }
            } else {
                vx = p->velocity.x;
                vy = p->velocity.y - p->gravity;
                vz = p->velocity.z;
                px = p->pos.x + vx;
                py = p->pos.y + vy;
                pz = p->pos.z + vz;
                floorY = p->floorY;
                p->life = life - p->decay;
                if (py < floorY) {
                    vx *= 0.9f;
                    vy *= -0.75f;
                    vz *= 0.9f;
                    py = 2.0f * floorY - py;
                    p->velocity.x = vx;
                    p->velocity.z = vz;
                }
                p->velocity.y = vy;
                p->pos.x = px;
                p->pos.y = py;
                p->pos.z = pz;
                height = p->height;
                width = p->width;
                speed = vx * vx + vy * vy + vz * vz;
                if (speed < 0.001f * 0.001f) {
                    cosA = 1.0f;
                    sinA = 0.0f;
                } else {
                    length = sqrtf(speed);
                    dotX = vx * v00 + vy * v01 + vz * v02;
                    dotY = vx * v10 + vy * v11 + vz * v12;
                    scale = -1.0f / length;
                    cosA = scale * dotX;
                    sinA = scale * dotY;
                }
                /* Skip the card when it is behind the camera or completely off screen. */
                do {
                    x = px * m00 + py * m10 + pz * m20 + m30;
                    y = px * m01 + py * m11 + pz * m21 + m31;
                    w = px * m03 + py * m13 + pz * m23 + m33;
                    if (w < 0.1f) goto next;
                    inv = 1.0f / w;
                    halfW = width * inv;
                    halfH = height * inv;
                    cosX = cosA * (scaleX * halfW);
                    sinX = sinA * (scaleX * halfH);
                    sinY = sinA * (scaleY * halfW);
                    cosY = cosA * (scaleY * halfH);
                    extentX = fabsf(x * inv) - fabsf(cosX) - fabsf(sinX);
                    extentY = fabsf(y * inv) - fabsf(sinY) - fabsf(cosY);
                    if (limitX < extentX) goto next;
                    if (limitY < extentY) goto next;
                } while (0);
                {
                    VEC3 pos;
                    unsigned int color = p->color;
                    unsigned int red = (unsigned int)((float)(color & 0xFF) * life);
                    unsigned int green = (unsigned int)((float)((color >> 8) & 0xFF) * life);
                    unsigned int blue = (unsigned int)((float)((color >> 16) & 0xFF) * life);
                    float angle;

                    color = PackChannels(red, green, blue, color >> 24);
                    pos.x = px;
                    pos.y = py;
                    pos.z = pz;
                    angle = atan2f(sinA, cosA);
                    DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                        width, height, color, WrapAngle(angle), 0,
                        0.0f / (float)context->width, (float)(size & 0xFFFF) / (float)context->width,
                        0.0f / (float)context->height, (float)((size >> 16) & 0xFFFF) / (float)context->height);
                }
            }
        next:
            p++;
        } while (p != end);
        node->count = end - first;
        node->first = first - (SparkParticle *)node->data;
    }
    return 0;
}
