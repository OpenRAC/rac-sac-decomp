/* GENPAR_CrateSmokeOuterEmit__FiPC28GENPAR_CrateSmokeOuterConfigPC17GENPAR_ConeVolumePC4VEC3iff -- 2832 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits the smoke that leaves the outer part of a breaking crate: each particle starts in a cone around the center of the
 * volume, follows the given velocity and turns at a random speed. Then comes the routine that moves and draws the particle system declared next.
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

static __inline__ void SetSpriteVertex(SpriteVertex *v, unsigned int uv, unsigned int color, int x, int y, int z)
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
typedef struct SnowConfig {
    char pad_00[0xC];
    float size;                             /* 0x0C */
    unsigned int color;                     /* 0x10 */
    char pad_14[0x10];
    float gravity;                          /* 0x24 */
    float decay;                            /* 0x28 */
} SnowConfig;

typedef struct SnowParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const SnowConfig *config;               /* 0x10 */
    VEC3 velocity;                          /* 0x14 */
    float cosA, sinA;                       /* 0x20 */
    float cosStep, sinStep;                 /* 0x28 */
} SnowParticle;

static int func_L08_0E45C8(SpriteVertex *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    SpriteVertex *v = vertices;
    SpriteVertex *vertexEnd = vertices + vertexCount;
    const DRAW_RenderContext *view = context->render;
    unsigned int width = context->width;
    unsigned int height = context->height << 16;
    unsigned int size = width | height;
    float centerX, centerY, centerZ, limitX, limitY, scaleX, scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    PAR_Group *node;

    LOAD_FULL_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        SnowParticle *p, *end;

        /* Drop the particles whose sprites do not fit in the rest of the buffer. */
        if (vertexEnd - v < node->count * 6) {
            node->count = (vertexEnd - v) / 6;
            if (node->count == 0)
                continue;
        }
        p = (SnowParticle *)node->data + node->first;
        end = p + node->count;
        do {
            const SnowConfig *config = p->config;
            float life = p->life - config->decay;
            float vy, px, py, pz, half, c, s, ds, dc, cosA, sinA;
            float relX, relY, relZ;
            int x0, y0, x1, y1, x2, y2, x3, y3, depth;
            unsigned int color;

            if (life < 0.0f) {
                *p = *--end;
                continue;
            }
            p->life = life;
            vy = p->velocity.y + config->gravity;
            px = p->pos.x + p->velocity.x;
            py = p->pos.y + vy;
            pz = p->pos.z + p->velocity.z;
            p->velocity.y = vy;
            p->pos.x = px;
            p->pos.y = py;
            p->pos.z = pz;
            ds = p->sinStep;
            dc = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = dc * c - ds * s;
            sinA = dc * s + ds * c;
            half = config->size;
            p->cosA = cosA;
            p->sinA = sinA;
            do {
                float x = px * m00 + py * m10 + pz * m20 + m30;
                float y = px * m01 + py * m11 + pz * m21 + m31;
                float z = px * m02 + py * m12 + pz * m22 + m32;
                float w = px * m03 + py * m13 + pz * m23 + m33;
                float inv, scaled, screenX, screenY, screenZ, halfW, halfH, nearX, nearY;
                float cosW, sinW, cosH, sinH;

                if (w < 0.1f)
                    goto hidden;
                inv = 1.0f / w;
                relX = x * inv;
                relY = y * inv;
                relZ = z * inv;
                scaled = half * inv;
                halfW = scaleX * scaled;
                halfH = scaleY * scaled;
                cosW = cosA * halfW;
                sinW = sinA * halfW;
                sinH = sinA * halfH;
                cosH = cosA * halfH;
                screenX = centerX + relX;
                screenY = centerY + relY;
                screenZ = centerZ + relZ;
                nearX = fabsf(relX) - fabsf(cosW) - fabsf(sinW);
                nearY = fabsf(relY) - fabsf(sinH) - fabsf(cosH);
                depth = (int)screenZ;
                x0 = (int)(screenX - cosW - sinW);
                y0 = (int)(screenY - sinH + cosH);
                x1 = (int)(screenX - cosW + sinW);
                y1 = (int)(screenY - sinH - cosH);
                x2 = (int)(screenX + cosW - sinW);
                y2 = (int)(screenY + sinH + cosH);
                x3 = (int)(screenX + cosW + sinW);
                y3 = (int)(screenY + sinH - cosH);
                if (limitX < nearX || limitY < nearY)
                    goto hidden;
            } while (0);
            color = config->color;
            x0 += 0xF0;
            x1 += 0xF0;
            x2 += 0xF0;
            x3 += 0xF0;
            y0 += 0x88;
            y1 += 0x88;
            y2 += 0x88;
            y3 += 0x88;
            do {
                SetSpriteVertex(&v[0], 0, color, x0, y0, depth);
                SetSpriteVertex(&v[1], 0, color, x0, y0, depth);
                SetSpriteVertex(&v[2], height, color, x1, y1, depth);
                SetSpriteVertex(&v[3], width, color, x2, y2, depth);
                SetSpriteVertex(&v[4], size, color, x3, y3, depth);
                SetSpriteVertex(&v[5], size, color, x3, y3, depth);
            } while (0);
            v += 6;
            p++;
            continue;
hidden:
            /* A flake that went behind the camera is not kept. */
            if (px * m03 + py * m13 + pz * m23 + m33 <= 0.0f)
                *p = *--end;
            else
                p++;
        } while (p != end);
        node->count = end - ((SnowParticle *)node->data + node->first);
    }
    return v - vertices;
}
