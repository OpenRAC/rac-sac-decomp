/* GENPAR_CrateSmokeOuterEmit__FiPC28GENPAR_CrateSmokeOuterConfigPC17GENPAR_ConeVolumePC4VEC3iff -- 2636 bytes.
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
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);

/* The view values that the particle loops keep in local variables. */
#define LOAD_VIEW(view) \
    limitX = (view)->limitX; \
    limitY = (view)->limitY; \
    scaleX = (view)->scaleX; \
    scaleY = (view)->scaleY; \
    m00 = (view)->m[0][0]; \
    m01 = (view)->m[0][1]; \
    m03 = (view)->m[0][3]; \
    m10 = (view)->m[1][0]; \
    m11 = (view)->m[1][1]; \
    m13 = (view)->m[1][3]; \
    m20 = (view)->m[2][0]; \
    m21 = (view)->m[2][1]; \
    m23 = (view)->m[2][3]; \
    m30 = (view)->m[3][0]; \
    m31 = (view)->m[3][1]; \
    m33 = (view)->m[3][3]


/* Projects a rotated card on the screen; jumps to the label when the card is behind the camera or off the screen. */
#define SKIP_HIDDEN_CARD(px, py, pz, cosA, sinA, size, hidden) \
    do { \
        float x = px * m00 + py * m10 + pz * m20 + m30; \
        float y = px * m01 + py * m11 + pz * m21 + m31; \
        float w = px * m03 + py * m13 + pz * m23 + m33; \
        float inv, scaled, screenX, screenY, halfW, halfH, nearX, nearY, sinH, cosH; \
        if (w < 0.1f) \
            goto hidden; \
        inv = 1.0f / w; \
        scaled = size * inv; \
        screenX = x * inv; \
        screenY = y * inv; \
        halfW = scaleX * scaled; \
        halfH = scaleY * scaled; \
        nearX = fabsf(screenX) - fabsf(cosA * halfW) - fabsf(sinA * halfW); \
        sinH = sinA * halfH; \
        cosH = cosA * halfH; \
        nearY = fabsf(screenY) - fabsf(sinH) - fabsf(cosH); \
        if (limitX < nearX || limitY < nearY) \
            goto hidden; \
    } while (0)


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
typedef struct DustConfig {
    char pad_00[0x14];
    float size;                             /* 0x14 */
    char pad_18[0x1C];
    float growth;                           /* 0x34 */
    unsigned int color;                     /* 0x38 */
    float alpha;                            /* 0x3C */
} DustConfig;

typedef struct DustParticle {
    float life;                             /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    const DustConfig *config;               /* 0x10 */
    float decay;                            /* 0x14 */
    VEC3 velocity;                          /* 0x18 */
    float cosA, sinA;                       /* 0x24 */
    float cosStep, sinStep;                 /* 0x2C */
} DustParticle;

static int func_L26_0F3260(void *unused, int unusedCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *view;
    unsigned int width, height;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *node;

    view = context->render;
    width = context->width;
    height = context->height;
    LOAD_VIEW(view);
    for (node = group->next; node != group; node = node->next) {
        DustParticle *p = (DustParticle *)node->data + node->first;
        DustParticle *end = p + node->count;

        do {
            const DustConfig *config = p->config;
            float life = p->life - p->decay;
            float vx, vy, vz, px, py, pz;
            float c, s, ds, dc, cosA, sinA;
            float half;
            unsigned int color;
            VEC3 pos;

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
            ds = p->sinStep;
            dc = p->cosStep;
            c = p->cosA;
            s = p->sinA;
            cosA = dc * c - ds * s;
            sinA = dc * s + ds * c;
            half = config->size + config->growth * life;
            p->cosA = cosA;
            p->sinA = sinA;
            SKIP_HIDDEN_CARD(px, py, pz, cosA, sinA, half, next);
            color = config->color | ((int)(config->alpha * life) << 24);
            pos.x = px;
            pos.y = py;
            pos.z = pz;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                0.25f, 0.25f, color, cosA, sinA, 0, 0.0f / (float)context->width, (float)width / (float)context->width,
                0.0f / (float)context->height, (float)height / (float)context->height);
next:
            p++;
        } while (p != end);
        node->count = end - ((DustParticle *)node->data + node->first);
    }
    return 0;
}
