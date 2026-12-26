/* func_L03_171698 -- 2000 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Update of the drops of goo in flight: a drop that reaches a surface that takes splats
 * leaves one there, the others are drawn as cards turned along their way across the
 * screen.
 */

/* The result of a yes or no question. */
typedef struct { unsigned char value; } Bool;

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct MobyModel {
    char pad_00[0x3C];
    int flags;                              /* 0x3C */
} MobyModel;

typedef struct MobyType {
    char pad_00[0x10];
    const MobyModel *model;                 /* 0x10 */
    char pad_14[0x37];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    const MobyType *type;                   /* 0x40 */
    char pad_44[0x20];
    int flags;                              /* 0x64 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    int unk_0C;
    Moby *moby;                             /* 0x10 */
    int kind;                               /* 0x14 */
} CollSurfaceInfo;

/* The view of the frame: the projection matrix, the camera, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    float view[4][4];                       /* 0x40 */
    char pad_80[0x4C];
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
    unsigned short system;                  /* 0x10 */
} PAR_Group;

typedef struct FlingyGooParticle {
    float life;                             /* 0x00 */
    float decay;                            /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 velocity;                          /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float height;                           /* 0x24 */
    float gravity;                          /* 0x28 */
    float width;                            /* 0x2C */
    int splatSystem;                        /* 0x30 */
} FlingyGooParticle;

extern float sqrtf(float x);
extern float fabsf(float x);
extern float atan2f(float y, float x);
extern int rand(void);
extern unsigned int fptoui(float x);

extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance,
    CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8,
    unsigned int arg9);

extern unsigned int PAR_GetSystemMaterial__Fi(int system);

extern struct DRAW_Card *DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const DRAW_RenderContext *context,
    const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float angle, int flags,
    float u0, float u1, float v0, float v1);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    float x = b->x * scale;
    float y = b->y * scale;
    float z = b->z * scale;

    out->x = a->x + x;
    out->y = a->y + y;
    out->z = a->z + z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ int IsMobySurface(const CollSurfaceInfo *info)
{
    return info->kind == 2;
}

/* The world itself and the mobys that behave like scenery take splats. */
static __inline__ Bool TakesSplat(const CollSurfaceInfo *info)
{
    Bool result;

    result.value = !IsMobySurface(info) || info->moby->type->category == 5 || info->moby->type->category == 4
        || info->moby->type->category == 6;
    return result;
}

extern void FlingyGoo_SpawnSplat__FiPC4VEC3PC15CollSurfaceInfo(int system, const VEC3 *pos, const CollSurfaceInfo *info);

/* Leaves the splat of a drop just off the surface it met. */
static __inline__ void SplatDrop(const FlingyGooParticle *p, const VEC3 *dir, float distance, const CollSurfaceInfo *info)
{
    VEC3 point;

    AddScaled(&point, &p->pos, dir, distance);
    AddScaled(&point, &point, &info->normal, 0.02f);
    FlingyGoo_SpawnSplat__FiPC4VEC3PC15CollSurfaceInfo(p->splatSystem, &point, info);
}

/* Moves the flying drops of goo, removes the ones that have hit something that takes a
 * splat, leaving one there, and draws the others as cards turned along their movement on
 * the screen. */
int func_L03_171698(void *vertices, int vertexCount, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    unsigned int width = context->width;
    unsigned int halfHeight = fptoui(context->height * 0.5f);
    unsigned int height = context->height;
    const DRAW_RenderContext *view = context->render;
    float rightX = view->view[0][0];
    float rightY = view->view[0][1];
    float rightZ = view->view[0][2];
    float upX = view->view[1][0];
    float upY = view->view[1][1];
    float upZ = view->view[1][2];
    float limitX = view->limitX;
    float limitY = view->limitY;
    float scaleX = view->scaleX;
    float scaleY = view->scaleY;
    float m00 = view->m[0][0];
    float m01 = view->m[0][1];
    float m03 = view->m[0][3];
    float m10 = view->m[1][0];
    float m11 = view->m[1][1];
    float m13 = view->m[1][3];
    float m20 = view->m[2][0];
    float m21 = view->m[2][1];
    float m23 = view->m[2][3];
    float m30 = view->m[3][0];
    float m31 = view->m[3][1];
    float m33 = view->m[3][3];
    PAR_Group *node;

    for (node = group->next; node != group; node = node->next) {
        FlingyGooParticle *begin = (FlingyGooParticle *)node->data + node->first;
        FlingyGooParticle *end = begin + node->count;
        FlingyGooParticle *p = begin;

        do {
            CollSurfaceInfo info;
            VEC3 dir;
            float life = p->life;
            float distance, length;
            float velocityX, velocityY, velocityZ, x, y, z;
            float cosine, sine, halfWidth, halfHeightSize, lengthSq;

            if (life < 0.0f) {
                if (p == begin) {
                    begin++;
                    p++;
                    continue;
                }
                *p = *--end;
                continue;
            }
            p->life = life - p->decay;
            velocityX = p->velocity.x;
            velocityY = p->velocity.y - p->gravity;
            velocityZ = p->velocity.z;
            x = p->pos.x + velocityX;
            y = p->pos.y + velocityY;
            z = p->pos.z + velocityZ;
            info.kind = 0;
            length = sqrtf(LengthSq(&p->velocity));
            Scale(&dir, &p->velocity, 1.0f / length);
            if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &p->pos, &dir, length,
                    0x28, 0, 0, 0)
                && TakesSplat(&info).value) {
                SplatDrop(p, &dir, distance, &info);
                if (p == begin) {
                    begin++;
                    p++;
                    continue;
                }
                *p = *--end;
                continue;
            }
            p->velocity.y = velocityY;
            p->pos.x = x;
            p->pos.y = y;
            p->pos.z = z;
            halfHeightSize = p->height;
            halfWidth = p->width;
            lengthSq = velocityX * velocityX + velocityY * velocityY + velocityZ * velocityZ;
            if (lengthSq < 0.001f * 0.001f) {
                cosine = 1.0f;
                sine = 0.0f;
            } else {
                float inv = -1.0f / sqrtf(lengthSq);

                cosine = inv * (velocityX * rightX + velocityY * rightY + velocityZ * rightZ);
                sine = inv * (velocityX * upX + velocityY * upY + velocityZ * upZ);
            }
            do {
                float projX = x * m00 + y * m10 + z * m20 + m30;
                float projY = x * m01 + y * m11 + z * m21 + m31;
                float w = x * m03 + y * m13 + z * m23 + m33;
                float inv, scaledW, scaledH, screenX, screenY, x0, x1, y0, y1, edgeX, edgeY;

                if (w < 0.1f)
                    goto next;
                inv = 1.0f / w;
                scaledW = halfWidth * inv;
                scaledH = halfHeightSize * inv;
                screenX = projX * inv;
                screenY = projY * inv;
                x0 = cosine * (scaleX * scaledW);
                x1 = sine * (scaleX * scaledH);
                y0 = sine * (scaleY * scaledW);
                y1 = cosine * (scaleY * scaledH);
                edgeX = fabsf(screenX) - fabsf(x0) - fabsf(x1);
                edgeY = fabsf(screenY) - fabsf(y0) - fabsf(y1);
                if (edgeX > limitX || edgeY > limitY)
                    goto next;
            } while (0);
            {
                int first = rand() & 1;
                unsigned int v0 = first ? 0 : halfHeight;
                unsigned int v1 = first ? halfHeight : height;
                VEC3 pos;
                float angle;

                pos.x = x;
                pos.y = y;
                pos.z = z;
                angle = atan2f(sine, cosine);
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &pos,
                    PAR_GetSystemMaterial__Fi(group->system), halfWidth, halfHeightSize, p->color, angle, 0,
                    0.0f / context->width, (float)width / context->width,
                    (float)v0 / context->height, (float)v1 / context->height);
            }
        next:
            p++;
        } while (p != end);
        node->count = end - begin;
        node->first = begin - (FlingyGooParticle *)node->data;
    }
    return 0;
}
