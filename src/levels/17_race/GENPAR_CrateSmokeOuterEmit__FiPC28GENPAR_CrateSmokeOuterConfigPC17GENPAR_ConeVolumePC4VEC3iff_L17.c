/* GENPAR_CrateSmokeOuterEmit__FiPC28GENPAR_CrateSmokeOuterConfigPC17GENPAR_ConeVolumePC4VEC3iff -- 2560 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the smoke that leaves the outer part of a breaking crate: each particle starts in a cone around the center of the
 * volume, follows the given velocity and turns at a random speed. Then comes the routine that moves and draws the particle system declared next.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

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
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void *PAR_Emit__FPiii(int *count, int system, int wanted);

/* One corner of a sprite, in the layout of the display lists. */
typedef struct SpriteVertex {
    unsigned int uv;                        /* 0x00: two halves, in texels */
    unsigned int color;                     /* 0x04 */
    short x, y, z;                          /* 0x08 */
    short pad_0E;
} SpriteVertex;

/* A flat sprite is given by two corners. The first one is the origin of the texture. */
static __inline__ void SetFirstCorner(SpriteVertex *v, int x, int y, int z, unsigned int color)
{
    do {
        v->uv = 0;
        v->x = x;
        v->y = y;
        v->z = z;
        v->color = color;
    } while (0);
}

static __inline__ void SetLastCorner(SpriteVertex *v, unsigned int uv, unsigned int color, int x, int y, int z)
{
    do {
        v->uv = uv;
        v->color = color;
        v->x = x;
        v->y = y;
        v->z = z;
    } while (0);
}

/* The same with the screen center and the depth column, for the systems that write their sprites themselves. */
#define LOAD_FULL_VIEW(view) \
    centerX = (view)->front.x; \
    centerY = (view)->front.y; \
    centerZ = (view)->front.z; \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    m00 = (view)->m[0][0]; \
    m01 = (view)->m[0][1]; \
    m02 = (view)->m[0][2]; \
    m03 = (view)->m[0][3]; \
    m10 = (view)->m[1][0]; \
    m11 = (view)->m[1][1]; \
    m12 = (view)->m[1][2]; \
    m13 = (view)->m[1][3]; \
    m20 = (view)->m[2][0]; \
    m21 = (view)->m[2][1]; \
    m22 = (view)->m[2][2]; \
    m23 = (view)->m[2][3]; \
    m30 = (view)->m[3][0]; \
    m31 = (view)->m[3][1]; \
    m32 = (view)->m[3][2]; \
    m33 = (view)->m[3][3]


/* rand() goes up to 2^31. */

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

typedef struct GENPAR_CrateSmokeOuterConfig {
    int pad_00;
    float size;                             /* 0x04 */
    char pad_08[0x14];
    float spin;                             /* 0x1C */
    char pad_20[8];
    float decay;                            /* 0x28 */
    float sizeStep;                         /* 0x2C */
    char pad_30[0x10];
    float spinStep;                         /* 0x40 */
} GENPAR_CrateSmokeOuterConfig;

typedef struct GENPAR_ConeVolume {
    VEC3 axisX;                             /* 0x00 */
    VEC3 axisY;                             /* 0x0C */
    VEC3 axisZ;                             /* 0x18 */
    VEC3 center;                            /* 0x24 */
    int pad_30;
    float radius;                           /* 0x34 */
    int pad_38;
    float angle;                            /* 0x3C */
    int pad_40;
    float radiusStep;                       /* 0x44 */
    float openingStep;                      /* 0x48 */
    float angleStep;                        /* 0x4C */
} GENPAR_ConeVolume;

typedef struct CrateSmokeOuterParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const GENPAR_CrateSmokeOuterConfig *config; /* 0x10 */
    VEC3 velocity;                          /* 0x14 */
    float cosA, sinA;                       /* 0x20 */
    float cosStep, sinStep;                 /* 0x28 */
} CrateSmokeOuterParticle;

void GENPAR_CrateSmokeOuterEmit__FiPC28GENPAR_CrateSmokeOuterConfigPC17GENPAR_ConeVolumePC4VEC3iff(int system,
    const GENPAR_CrateSmokeOuterConfig *config, const GENPAR_ConeVolume *volume, const VEC3 *velocity, int wanted, float time, float timeStep)
{
    float size = config->size;
    float sizeStep = config->sizeStep;
    float spin = config->spin;
    float spinStep = config->spinStep;
    float radius = volume->radius;
    float radiusStep = volume->radiusStep;
    float openingStep = volume->openingStep;
    float angle = volume->angle;
    float angleStep = volume->angleStep;
    float centerX = volume->center.x;
    float centerY = volume->center.y;
    float centerZ = volume->center.z;
    float xx = volume->axisX.x;
    float xy = volume->axisX.y;
    float xz = volume->axisX.z;
    float yx = volume->axisY.x;
    float yy = volume->axisY.y;
    float yz = volume->axisY.z;
    float zx = volume->axisZ.x;
    float zy = volume->axisZ.y;
    float zz = volume->axisZ.z;
    float now = time;
    int count;

    rand();
    while (wanted > 0) {
        CrateSmokeOuterParticle *first = PAR_Emit__FPiii(&count, system, wanted);
        CrateSmokeOuterParticle *end;
        CrateSmokeOuterParticle *p;

        if (count == 0)
            break;
        end = first + count;
        for (p = first; p != end; p++) {
            VEC3 *v = &p->velocity;
            float r, scale, age, vx, vy, vz, x, y, z;
            float dist, theta, phi, cosT, sinT, cosP, sinP, a, b;
            float heading, spinAngle, cosH, sinH, cosS, sinS;

            r = rand();
            scale = size + sizeStep * r;
            age = 1.0f - now;
            vx = velocity->x;
            vy = velocity->y;
            vz = velocity->z;
            x = centerX + vx * age;
            y = centerY + vy * age;
            z = centerZ + vz * age;

            /* A random direction inside the cone, at a random distance. */
            r = rand();
            dist = radius + radiusStep * r;
            r = rand();
            theta = angle + angleStep * r;
            if (theta > 3.14159265f)
                theta -= 6.2831853f;
            else if (theta < -3.14159265f)
                theta += 6.2831853f;
            cosT = cosf(theta);
            sinT = SinFromCos(theta, cosT);
            r = rand();
            phi = openingStep * r + 0.0f;
            cosP = cosf(phi);
            sinP = SinFromCos(phi, cosP);
            a = sinT * sinP;
            b = cosT * sinP;
            x += (cosP * zx + a * yx + b * xx) * dist;
            y += (cosP * zy + a * yy + b * xy) * dist;
            z += (cosP * zz + a * yz + b * xz) * dist;

            /* A random heading, and a random spin one way or the other. */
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
            p->life = 1.0f - age * config->decay;
            p->config = config;
            now += timeStep;
        }
        wanted -= count;
    }
}

/* The particle systems that follow the emitter in the original file, one per level. */
typedef struct AirBubbleConfig {
    char pad_00[0x10];
    float size;                             /* 0x10 */
    char pad_14[0x14];
    unsigned int color;                     /* 0x28 */
    float alpha;                            /* 0x2C */
} AirBubbleConfig;

typedef struct AirBubbleParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const AirBubbleConfig *config;      /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float scale;                            /* 0x24 */
    const MATRIX4 *space;                   /* 0x28 */
} AirBubbleParticle;

static int func_L17_0EDC70(SpriteVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    SpriteVertex *v = vertices;
    SpriteVertex *vertexEnd = vertices + vertexCount;
    const DRAW_RenderContext *view = context->render;
    unsigned int size = context->width | (context->height << 16);
    float centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    PAR_Group *node;

    LOAD_FULL_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        AirBubbleParticle *p, *end;

        /* Drop the particles whose sprites do not fit in the rest of the buffer. */
        if (vertexEnd - v < node->count * 2) {
            node->count = (vertexEnd - v) / 2;
            if (node->count == 0)
                continue;
        }
        p = (AirBubbleParticle *)node->data + node->first;
        end = p + node->count;
        do {
            const AirBubbleConfig *config = p->config;
            float life = p->life - p->decay;
            float vx, vy, vz, px, py, pz, half;
            const MATRIX4 *space;
            float wx, wy, wz;
            float relX, relY, relZ;
            int left, top, right, bottom, depth;
            unsigned int color;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            p->life = life;
            vx = p->velocity.x;
            vy = p->velocity.y;
            vz = p->velocity.z;
            px = p->pos.x + vx;
            py = p->pos.y + vy;
            pz = p->pos.z + vz;
            p->pos.x = px;
            p->pos.y = py;
            p->pos.z = pz;
            space = p->space;
            wx = px * space->m[0][0] + py * space->m[1][0] + pz * space->m[2][0] + space->m[3][0];
            wy = px * space->m[0][1] + py * space->m[1][1] + pz * space->m[2][1] + space->m[3][1];
            wz = px * space->m[0][2] + py * space->m[1][2] + pz * space->m[2][2] + space->m[3][2];
            half = config->size;
            half *= p->scale;
            do {
                float x = wx * m00 + wy * m10 + wz * m20 + m30;
                float y = wx * m01 + wy * m11 + wz * m21 + m31;
                float z = wx * m02 + wy * m12 + wz * m22 + m32;
                float w = wx * m03 + wy * m13 + wz * m23 + m33;
                float inv, scaled, screenX, screenY, halfW, halfH, nearX, nearY;

                if (w < 0.1f)
                    goto next;
                inv = 1.0f / w;
                relX = x * inv;
                relY = y * inv;
                relZ = z * inv;
                scaled = half * inv;
                halfW = scaleX * scaled;
                halfH = scaleY * scaled;
                screenX = centerX + relX;
                screenY = centerY + relY;
                left = (int)(screenX - halfW);
                top = (int)(screenY - halfH);
                right = (int)(screenX + halfW);
                bottom = (int)(screenY + halfH);
                depth = (int)(centerZ + relZ);
                nearX = fabsf(relX) - halfW;
                nearY = fabsf(relY) - halfH;
                if (limitX < nearX || limitY < nearY)
                    goto next;
            } while (0);
            color = config->color | ((int)(config->alpha * life) << 24);
            SetFirstCorner(&v[0], left, top, depth, color);
            do {
                SetLastCorner(&v[1], size, color, right, bottom, depth);
            } while (0);
            v += 2;
next:
            p++;
        } while (p != end);
        node->count = end - ((AirBubbleParticle *)node->data + node->first);
    }
    return v - vertices;
}
