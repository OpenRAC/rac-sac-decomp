/* MobyOffsetGlow_SetPosition__FP8ParticleP19MobyOffsetGlow_Data -- 2220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places a glow particle at a fixed offset in the space of the object it is
 * attached to, then pulls it towards the camera by half its size. It tests twice
 * whether the camera has been updated, as the retail code does.
 * Then come the comparison and the routine of the particle system declared next, which moves the particles and draws the
 * visible ones from back to front. It stores the smallest size first and overwrites it while the particle is still growing
 * or shrinking, as the retail code does.
 *
 * Adapted from rac-sac-decomp src/levels/shared/MobyOffsetGlow_SetPosition__FP8ParticleP19MobyOffsetGlow_Data_L03.c.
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

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[3][4];                       /* 0x40 */
    VEC3 eye;                               /* 0x70 */
    float field_7C;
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

extern unsigned char g_cam_HasBeenUpdated;
extern float g_cam_worldMat[4][4];
extern const MATRIX4 g_identityMatrix;
extern float sqrtf(float x);
extern float cosf(float value);
extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);
extern void qsort(void *base, unsigned int count, unsigned int width, int (*comparator)(const void *, const void *));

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

/* The sine of an angle between -pi and pi whose cosine is known. */
static __inline__ float SinFromCos(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

/* A particle of the system whose routine follows. */
typedef struct DebrisParticle {
    float life;                             /* 0x00 */
    float decay;                            /* 0x04 */
    float growLife;                         /* 0x08 */
    float shrink;                           /* 0x0C */
    float shrinkStep;                       /* 0x10 */
    float fadeLife;                         /* 0x14 */
    VEC3 pos;                               /* 0x18 */
    VEC3 velocity;                          /* 0x24 */
    unsigned int color;                     /* 0x30 */
    float minSize;                          /* 0x34 */
    float sizeRange;                        /* 0x38 */
    float gravity;                          /* 0x3C */
    float spin;                             /* 0x40 */
    float cosA;                             /* 0x44 */
    float sinA;                             /* 0x48 */
    float drag;                             /* 0x4C */
    float spinDrag;                         /* 0x50 */
    float minSpin;                          /* 0x54 */
    float floorY;                           /* 0x58 */
    float size;                             /* 0x5C */
} DebrisParticle;

/* A visible particle and its distance along the view. */
typedef struct SortEntry {
    int depth;                              /* 0x00 */
    DebrisParticle *particle;               /* 0x04 */
} SortEntry;

/* Orders the farthest particle first. */
static int func_L01_150F88(const void *a, const void *b)
{
    return ((const SortEntry *)b)->depth - ((const SortEntry *)a)->depth;
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static int func_L01_150F98(void *unused, int vertexCount, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    SortEntry entries[512];
    SortEntry *entry = entries;
    SortEntry *lastEntry = entries + 512;
    int budget = vertexCount / 6;
    const DRAW_RenderContext *render = context->render;
    float eyeX = render->eye.x;
    float eyeY = render->eye.y;
    float eyeZ = render->eye.z;
    float viewX = render->view[2][0];
    float viewY = render->view[2][1];
    float viewZ = render->view[2][2];
    PAR_Group *node;
    const SortEntry *sorted;
    int visible;
    unsigned int size;

    for (node = group->next; node != group; node = node->next) {
        DebrisParticle *first, *end, *p;

        if (node->count > budget) {
            node->count = budget;
            if (node->count == 0)
                continue;
        }
        first = (DebrisParticle *)node->data + node->first;
        end = first + node->count;
        p = first;
        do {
            float life = p->life;

            p->life = life - p->decay;
            if (p->life <= 0.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    *p = *--end;
                }
                continue;
            } else {
                float drag, vx, vy, vz, newX, newY, newZ;
                float x, y, z, depth, angle, cosine, sine, oldCos, oldSin;

                p->size = p->minSize;
                if (life >= p->growLife) {
                    p->size = p->sizeRange + p->minSize;
                } else if (p->shrink > 0.0f) {
                    p->size += p->sizeRange * p->shrink;
                    p->shrink -= p->shrinkStep;
                }
                drag = p->drag;
                vx = p->velocity.x * drag;
                vz = p->velocity.z * drag;
                vy = p->velocity.y - p->gravity;
                newX = p->pos.x + vx;
                newY = p->pos.y + vy;
                newZ = p->pos.z + vz;
                p->velocity.x = vx;
                p->velocity.y = vy;
                p->velocity.z = vz;
                SetVec3(&p->pos, newX, newY, newZ);
                if (vy < 0.0f && newY < p->floorY + p->size) {
                    p->pos.y = p->floorY + p->size;
                    p->velocity.y = 0.0f;
                    p->gravity = 0.0f;
                }
                x = p->pos.x;
                y = p->pos.y;
                z = p->pos.z;
                p->spin *= p->spinDrag;
                if (fabsf(p->spin) < fabsf(p->minSpin))
                    p->spin = p->minSpin;
                angle = p->spin;
                cosine = cosf(angle);
                sine = SinFromCos(angle, cosine);
                oldCos = p->cosA;
                oldSin = p->sinA;
                p->cosA = cosine * oldCos - sine * oldSin;
                p->sinA = cosine * oldSin + sine * oldCos;
                depth = (x - eyeX) * viewX + (y - eyeY) * viewY + (z - eyeZ) * viewZ;
                if (depth > 0.1f && entry != lastEntry) {
                    entry->particle = p;
                    entry->depth = (int)(depth * 10000.0f);
                    entry++;
                    budget--;
                }
            }
            p++;
        } while (p != end);
        node->count = end - first;
        node->first = first - (DebrisParticle *)node->data;
    }

    visible = entry - entries;
    qsort(entries, visible, sizeof(SortEntry), func_L01_150F88);
    size = context->width | (context->height << 16);
    for (sorted = entries; sorted != entries + visible; sorted++) {
        DebrisParticle *p = sorted->particle;
        unsigned int color = p->color;
        float x = p->pos.x;
        float y = p->pos.y;
        float z = p->pos.z;
        float cosA = p->cosA;
        float sinA = p->sinA;
        float radius = p->size;
        VEC3 pos;

        if (p->life < p->fadeLife) {
            unsigned int alpha = (unsigned int)((float)((color >> 24) & 0xFF) * p->life / p->fadeLife);

            color = (color & 0xFFFFFF) | (alpha << 24);
        }
        pos.x = x;
        pos.y = y;
        pos.z = z;
        DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
            radius, radius, color, cosA, sinA, 0,
            0.0f / (float)context->width, (float)(size & 0xFFFF) / (float)context->width,
            0.0f / (float)context->height, (float)((size >> 16) & 0xFFFF) / (float)context->height);
    }
    return 0;
}
