/* SimpleFlame_Update__FP8Particle -- 1852 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves, turns, shrinks and fades a flame for a frame, relative to its parent if it has one, and frees it
 * when its life runs out. The second function moves and fades the flashes of a group, then writes
 * two sprite corners for each one in view.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

/* The motion of a flame, kept behind the drawn part of the particle. */
typedef struct FlameMotion {
    VEC3 pos;                               /* 0x00 */
    VEC3 velocity;                          /* 0x0C */
    float life;                             /* 0x18 */
    int unk_1C;
    float stepSin;                          /* 0x20 */
    float stepCos;                          /* 0x24 */
    int startAlpha;                         /* 0x28 */
    int endAlpha;                           /* 0x2C */
    float shrink;                           /* 0x30 */
    const MATRIX4 *parent;                  /* 0x34 */
    float fade;                             /* 0x38 */
    float fadeStep;                         /* 0x3C */
} FlameMotion;

typedef struct Particle {
    char pad_00[8];
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
    float size;                             /* 0x18 */
    float sinA;                             /* 0x1C */
    float cosA;                             /* 0x20 */
    FlameMotion motion;                     /* 0x24 */
} Particle;

typedef struct UpdatingParticle {
    void *particle;                         /* 0x00 */
} UpdatingParticle;

extern UpdatingParticle g_part_updatingPar;
extern void PAR_UnitDestroy__FPv(void *p);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Vec3Add(VEC3 *out, const VEC3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

/* The larger of two values, by reference. */
static __inline__ const float *MaxRef(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

/* Takes an amount from a value, down to zero. */
static __inline__ void Shrink(float *value, float amount)
{
    float zero;

    *value -= amount;
    zero = 0.0f;
    *value = *MaxRef(&zero, value);
}

/* Releases a particle and clears the pointer to it; the one being updated is only marked as gone. */
#define DESTROY_PARTICLE(p) \
    do { \
        if ((p) != 0) { \
            if ((p) == g_part_updatingPar.particle) { \
                g_part_updatingPar.particle = 0; \
            } else { \
                PAR_UnitDestroy__FPv(p); \
            } \
            (p) = 0; \
        } \
    } while (0)

void SimpleFlame_Update__FP8Particle(Particle *p)
{
    FlameMotion *m = &p->motion;
    float sinA, cosA, stepSin, stepCos;

    m->life -= 1.0f / 25.0f;
    if (m->life <= 0.0f) {
        DESTROY_PARTICLE(p);
        return;
    }
    Vec3Add(&m->pos, &m->velocity);
    Shrink(&p->size, m->shrink);
    cosA = p->cosA;
    sinA = p->sinA;
    stepSin = m->stepSin;
    stepCos = m->stepCos;
    p->cosA = stepCos * cosA - stepSin * sinA;
    p->sinA = stepCos * sinA + stepSin * cosA;
    p->color = (p->color & 0xFFFFFF) | (((int)((float)(p->motion.endAlpha - p->motion.startAlpha) * m->fade) + p->motion.startAlpha) << 24);
    if (m->parent != 0) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&p->pos, m->parent, &m->pos);
    } else {
        p->pos.x = m->pos.x;
        p->pos.y = m->pos.y;
        p->pos.z = m->pos.z;
    }
    m->fade += m->fadeStep;
}

/* The view of the frame: the projection matrix, then the center of the screen and the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x80];
    float centerX;                          /* 0xC0 */
    float centerY;                          /* 0xC4 */
    float depthScale;                       /* 0xC8 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} DRAW_RenderContext;

typedef struct PAR_UpdateAndTesselateContext {
    const DRAW_RenderContext *render;       /* 0x00 */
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
} PAR_Group;

/* One corner of a screen sprite. */
typedef struct SpriteVertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    short x, y;                             /* 0x08 */
    unsigned short z;                       /* 0x0C */
    short pad_0E;
} SpriteVertex;

typedef struct FlashParticle {
    int unk_00;
    unsigned char hidden;                   /* 0x04 */
    char pad_05;
    short depthOffset;                      /* 0x06 */
    unsigned int color;                     /* 0x08 */
    VEC3 pos;                               /* 0x0C */
    float size;                             /* 0x18 */
    char pad_1C[8];
    float life;                             /* 0x24 */
    int unk_28;
    float shrink;                           /* 0x2C */
    int startAlpha;                         /* 0x30 */
    int endAlpha;                           /* 0x34 */
    float fade;                             /* 0x38 */
    float fadeStep;                         /* 0x3C */
    const VEC3 *follow;                     /* 0x40 */
    unsigned char atCamera;                 /* 0x44 */
    char pad_45[0x27];
} FlashParticle;

extern unsigned char g_cam_HasBeenUpdated;
extern const MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern float fabsf(float x);

/* The matrix of the camera, or none before its first update. */
static __inline__ const MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated)
        return &g_cam_worldMat;
    return 0;
}

static __inline__ void Vec4Copy(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Vec4AddScaled(VEC4 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ const int *ClampRef(const int *value, const int *low, const int *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static __inline__ int Clamp(int value, int low, int high)
{
    return *ClampRef(&value, &low, &high);
}

static __inline__ void SetCorner(SpriteVertex *vert, int x, int y, int z)
{
    vert->x = x;
    vert->y = y;
    vert->z = z;
}

/* Projects a sprite on the screen and gives its corners and its depth; jumps to the label when the sprite is behind
 * the camera or off the screen. */
#define PROJECT_SPRITE(px, py, pz, size, left, top, right, bottom, depth, hidden) \
    do { \
        float x = px * m00 + py * m10 + pz * m20 + m30; \
        float y = px * m01 + py * m11 + pz * m21 + m31; \
        float z = px * m02 + py * m12 + pz * m22 + m32; \
        float w = px * m03 + py * m13 + pz * m23 + m33; \
        float inv, scaled, screenX, screenY, screenZ, halfW, halfH, nearX, nearY; \
        if (w < 0.1f) \
            goto hidden; \
        inv = 1.0f / w; \
        scaled = size * inv; \
        screenX = x * inv; \
        screenY = y * inv; \
        screenZ = z * inv; \
        halfW = scaleX * scaled; \
        halfH = scaleY * scaled; \
        nearX = fabsf(screenX) - halfW; \
        nearY = fabsf(screenY) - halfH; \
        left = (int)(centerX + screenX - halfW); \
        top = (int)(centerY + screenY - halfH); \
        right = (int)(centerX + screenX + halfW); \
        bottom = (int)(centerY + screenY + halfH); \
        depth = (int)(depthScale + screenZ); \
        if (limitX < nearX || limitY < nearY) \
            goto hidden; \
    } while (0)

/* The two corners of a sprite. */
#define PUT_FIRST_CORNER(vert, texel, tint, x, y, z) \
    do { \
        (vert)->uv = texel; \
        SetCorner(vert, x, y, z); \
        (vert)->color = tint; \
    } while (0)

#define PUT_LAST_CORNER(vert, texel, tint, x, y, z) \
    do { \
        (vert)->uv = texel; \
        (vert)->color = tint; \
        SetCorner(vert, x, y, z); \
    } while (0)

#define WRITE_SPRITE(verts, texels, color, left, top, right, bottom, depth) \
    do { \
        PUT_FIRST_CORNER(&(verts)[0], 0, color, left, top, depth); \
        PUT_LAST_CORNER(&(verts)[1], texels, color, right, bottom, depth); \
    } while (0)

/* Moves and fades the flashes of a group and writes two sprite corners for each one in view. */
static int func_L03_17C818(SpriteVertex *start, int maxVerts, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    SpriteVertex *vertsEnd = start + maxVerts;
    SpriteVertex *verts = start;
    const DRAW_RenderContext *view = context->render;
    unsigned int height = context->height;
    unsigned int width = context->width;
    unsigned int texels = width | (height << 16);
    float centerX = view->centerX;
    float centerY = view->centerY;
    float depthScale = view->depthScale;
    float limitX = view->limitX;
    float limitY = view->limitY;
    float scaleX = view->scaleX;
    float scaleY = view->scaleY;
    float m00 = view->m[0][0];
    float m01 = view->m[0][1];
    float m02 = view->m[0][2];
    float m03 = view->m[0][3];
    float m10 = view->m[1][0];
    float m11 = view->m[1][1];
    float m12 = view->m[1][2];
    float m13 = view->m[1][3];
    float m20 = view->m[2][0];
    float m21 = view->m[2][1];
    float m22 = view->m[2][2];
    float m23 = view->m[2][3];
    float m30 = view->m[3][0];
    float m31 = view->m[3][1];
    float m32 = view->m[3][2];
    float m33 = view->m[3][3];
    PAR_Group *node;
    PAR_Group *next;

    for (node = group->next, next = node->next; node != group; node = next, next = node->next) {
        FlashParticle *p = (FlashParticle *)node->data + node->first;
        FlashParticle *last = p + node->count;

        do {
            p->life -= 1.0f / 25.0f;
            if (p->life <= 0.0f) {
                *p = *--last;
                continue;
            }
            if (p->atCamera) {
                const MATRIX4 *camera;
                VEC4 pos;

                if (CameraMatrix() != 0) {
                    camera = CameraMatrix();
                } else {
                    camera = &g_identityMatrix;
                }
                Vec4Copy(&pos, &camera->row[3]);
                Vec4AddScaled(&pos, &camera->row[2], 2.0f);
                Vec3Copy(&p->pos, (const VEC3 *)&pos);
            } else if (p->follow != 0) {
                Vec3Copy(&p->pos, p->follow);
            }
            Shrink(&p->size, p->shrink);
            p->color = (p->color & 0xFFFFFF) | (((int)((float)(p->endAlpha - p->startAlpha) * p->fade) + p->startAlpha) << 24);
            p->fade += p->fadeStep;
            if (!p->hidden) {
                float px = p->pos.x;
                float py = p->pos.y;
                float pz = p->pos.z;
                float size = p->size;
                int left, top, right, bottom, depth;
                unsigned int color;

                PROJECT_SPRITE(px, py, pz, size, left, top, right, bottom, depth, skip);
                depth = Clamp(depth + p->depthOffset, 0, 0xFFFF);
                color = p->color;
                if (vertsEnd - verts >= 2) {
                    WRITE_SPRITE(verts, texels, color, left, top, right, bottom, depth);
                    verts += 2;
                }
            }
skip:
            p++;
        } while (p != last);
        node->count = last - ((FlashParticle *)node->data + node->first);
    }
    return verts - start;
}
