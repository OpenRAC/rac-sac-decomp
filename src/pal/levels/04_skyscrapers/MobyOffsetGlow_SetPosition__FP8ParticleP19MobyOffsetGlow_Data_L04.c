/* MobyOffsetGlow_SetPosition__FP8ParticleP19MobyOffsetGlow_Data -- 1768 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Places a glow particle at a fixed offset in the space of the object it is
 * attached to, then pulls it towards the camera by half its size. The function
 * that follows it updates and draws the glows that swirl around a moby: each one
 * circles the moby, spins, shrinks and changes colour once its life is over, and
 * is replaced by the last one when it has faded out.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float m[4][4]; } MATRIX4;

typedef struct Particle {
    char pad_00[0xC];
    VEC3 pos;                               /* 0x0C */
    float size;                             /* 0x18 */
} Particle;

typedef struct MobyOffsetGlow_Data {
    VEC3 offset;                            /* 0x00 */
    const float *matrix;                    /* 0x0C */
} MobyOffsetGlow_Data;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;                          /* 0x30 */
    char pad_3C[0x28];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct SwirlConfig {
    char pad_00[0x28];
    unsigned int color;                     /* 0x28 */
    unsigned int fadeColor;                 /* 0x2C */
} SwirlConfig;

/* One block of a particle group; the group itself is the list head. */
typedef struct ParBlock {
    struct ParBlock *prev;                  /* 0x00 */
    struct ParBlock *next;                  /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short start;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short material;                /* 0x10 */
    const Moby *moby;                       /* 0x14 */
    const SwirlConfig *config;              /* 0x18 */
} ParBlock;

typedef ParBlock PAR_Group;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct Camera {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x8C];
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} Camera;

typedef struct RenderContext {
    const Camera *camera;                   /* 0x00 */
} RenderContext;

typedef struct SwirlGlow {
    float life;                             /* 0x00 */
    float size;                             /* 0x04 */
    float spinCos;                          /* 0x08 */
    float spinSin;                          /* 0x0C */
    float spinStepSin;                      /* 0x10 */
    float spinStepCos;                      /* 0x14 */
    float orbitCos;                         /* 0x18 */
    float orbitSin;                         /* 0x1C */
    float orbitStepSin;                     /* 0x20 */
    float orbitStepCos;                     /* 0x24 */
    float radius;                           /* 0x28 */
    float radiusStep;                       /* 0x2C */
    float height;                           /* 0x30 */
    float lifeStep;                         /* 0x34 */
    unsigned char fading;                   /* 0x38 */
} SwirlGlow;

extern unsigned char g_cam_HasBeenUpdated;
extern float g_cam_worldMat[4][4];
extern const MATRIX4 g_identityMatrix;
extern float sqrtf(float x);
extern float fabsf(float x);
extern float atan2f(float y, float x);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const void *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, float angle, int index, float u0, float v0, float u1, float v1);

static __inline__ const float *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return g_cam_worldMat[0];
    }
    return 0;
}

static __inline__ void Scale(VEC3 *out, const float *v, float k)
{
    out->x = k * v[0];
    out->y = k * v[1];
    out->z = k * v[2];
}

static __inline__ void Add(VEC3 *out, const float *a, const VEC3 *b)
{
    out->x = a[0] + b->x;
    out->y = a[1] + b->y;
    out->z = a[2] + b->z;
}

static __inline__ void Accumulate(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

static __inline__ void Sub(VEC3 *out, const float *a, const VEC3 *b)
{
    out->x = a[0] - b->x;
    out->y = a[1] - b->y;
    out->z = a[2] - b->z;
}

/* Gives a vector a new length, or copies it when it is almost zero. */
static __inline__ void SetLength(VEC3 *out, const VEC3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 9.5367431640625e-07f) {
        *out = *v;
    } else {
        float scale = length / sqrtf(square);

        out->x = v->x * scale;
        out->y = v->y * scale;
        out->z = v->z * scale;
    }
}

static __inline__ void TransformPoint(VEC3 *out, const float *m, const VEC3 *p)
{
    VEC3 part;
    float x = p->x;
    float y = p->y;
    float z = p->z;

    Scale(&part, m, x);
    Add(out, m + 12, &part);
    Scale(&part, m + 4, y);
    Accumulate(out, &part);
    Scale(&part, m + 8, z);
    Accumulate(out, &part);
}

void MobyOffsetGlow_SetPosition__FP8ParticleP19MobyOffsetGlow_Data(Particle *self, MobyOffsetGlow_Data *data)
{
    VEC3 pos;
    const float *camera;

    TransformPoint(&pos, data->matrix, &data->offset);
    if (CameraMatrix() != 0) {
        camera = CameraMatrix();
    } else {
        camera = g_identityMatrix.m[0];
    }
    {
        VEC3 toCamera;

        Sub(&toCamera, camera + 12, &pos);
        SetLength(&toCamera, &toCamera, self->size * 0.5f);
        Accumulate(&pos, &toCamera);
    }
    self->pos.x = pos.x;
    self->pos.y = pos.y;
    self->pos.z = pos.z;
}

/* Projects a turned card at (x, y, z) on the view and leaves for the label when it is
 * too close to the camera or completely outside. */
#define CULL_CARD(x, y, z, size, cosine, sine, outside) \
    do { \
        float screenX = (x) * m00 + (y) * m10 + (z) * m20 + m30; \
        float screenY = (x) * m01 + (y) * m11 + (z) * m21 + m31; \
        float w = (x) * m03 + (y) * m13 + (z) * m23 + m33; \
        float inverse, screenSize, width, height; \
        float cosWidth, sinWidth, sinHeight, cosHeight; \
        float edgeX, edgeY; \
        if (w < 0.1f) { \
            goto outside; \
        } \
        inverse = 1.0f / w; \
        screenSize = (size) * inverse; \
        width = scaleX * screenSize; \
        height = scaleY * screenSize; \
        cosWidth = (cosine) * width; \
        sinWidth = (sine) * width; \
        sinHeight = (sine) * height; \
        cosHeight = (cosine) * height; \
        edgeX = fabsf(screenX * inverse) - fabsf(cosWidth) - fabsf(sinWidth); \
        edgeY = fabsf(screenY * inverse) - fabsf(sinHeight) - fabsf(cosHeight); \
        if (edgeX > limitX) { \
            goto outside; \
        } \
        if (edgeY > limitY) { \
            goto outside; \
        } \
    } while (0)

void *func_L04_16D490(void *data, int unused, PAR_Group *group, const RenderContext *context)
{
    const Moby *moby = group->moby;
    const SwirlConfig *config;
    const Camera *camera;
    ParBlock *block;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;

    if (!(moby->flags & 1)) {
        return 0;
    }
    config = group->config;
    camera = context->camera;
    limitX = camera->limitX;
    limitY = camera->limitY;
    scaleX = camera->scaleX;
    scaleY = camera->scaleY;
    m00 = camera->m[0][0];
    m01 = camera->m[0][1];
    m03 = camera->m[0][3];
    m10 = camera->m[1][0];
    m11 = camera->m[1][1];
    m13 = camera->m[1][3];
    m20 = camera->m[2][0];
    m21 = camera->m[2][1];
    m23 = camera->m[2][3];
    m30 = camera->m[3][0];
    m31 = camera->m[3][1];
    m33 = camera->m[3][3];
    for (block = group->next; block != group; block = block->next) {
        SwirlGlow *p = (SwirlGlow *)block->data + block->start;
        SwirlGlow *last = p + block->count;

        do {
            float size, height, radius;
            float oldSpinCos, oldSpinSin, oldOrbitCos, oldOrbitSin;
            float spinCos, spinSin, orbitCos, orbitSin;
            float x, y, z, angle;
            VEC3 pos;
            unsigned int color;

            if (p->life <= 0.0f) {
                if (p->fading) {
                    *p = *--last;
                    continue;
                }
                p->life = 1.0f;
                p->fading = 1;
            }
            size = p->size;
            color = config->color;
            if (p->fading) {
                p->life -= 1.0f / 25.0f;
                size *= p->life;
                color = MU_LerpColor__FUiUif(config->fadeColor, config->color, p->life);
            } else {
                p->life -= p->lifeStep;
            }
            oldSpinCos = p->spinCos;
            oldSpinSin = p->spinSin;
            oldOrbitCos = p->orbitCos;
            oldOrbitSin = p->orbitSin;
            spinCos = oldSpinCos * p->spinStepCos - oldSpinSin * p->spinStepSin;
            spinSin = oldSpinSin * p->spinStepCos + oldSpinCos * p->spinStepSin;
            orbitCos = oldOrbitCos * p->orbitStepCos - oldOrbitSin * p->orbitStepSin;
            orbitSin = oldOrbitSin * p->orbitStepCos + oldOrbitCos * p->orbitStepSin;
            radius = p->radius + p->radiusStep;
            height = p->height;
            p->spinCos = spinCos;
            p->spinSin = spinSin;
            p->orbitCos = orbitCos;
            p->orbitSin = orbitSin;
            p->radius = radius;
            x = moby->position.x + orbitCos * radius;
            y = moby->position.y + height;
            z = moby->position.z + orbitSin * radius;
            CULL_CARD(x, y, z, size, spinCos, spinSin, next);
            angle = atan2f(spinSin, spinCos);
            pos.x = x;
            pos.y = y;
            pos.z = z;
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &pos,
                PAR_GetSystemMaterial__Fi(group->material), size, size, color, angle, 0, 0.0f, 1.0f, 0.0f, 1.0f);
next:
            p++;
        } while (p != last);
        block->count = last - ((SwirlGlow *)block->data + block->start);
    }
    return 0;
}
