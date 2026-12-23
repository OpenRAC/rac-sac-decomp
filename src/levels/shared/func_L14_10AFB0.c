/* func_L14_10AFB0 -- 2288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests the step of a projectile against the world, its owner excepted, and blows it up facing the
 * surface it hits. The second function ages the trails of a particle system and draws each one
 * as a row of cards behind its moby.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[0x18];
    struct ProjectileState *state;          /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct ProjectileState {
    Moby *owner;                            /* 0x00 */
} ProjectileState;

typedef struct CollSurfaceInfo {
    VEC4 normal;                            /* 0x00 */
    Moby *moby;                             /* 0x10 */
    int type;                               /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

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

/* The look of a trail. */
typedef struct TrailConfig {
    int unk_00;
    float size;                             /* 0x04 */
    char pad_08[0xC];
    int numCards;                           /* 0x14 */
    char pad_18[0x8];
    float decay;                            /* 0x20 */
    float fadeRate;                         /* 0x24 */
    float sizeStep;                         /* 0x28 */
    float spacing;                          /* 0x2C */
} TrailConfig;

typedef struct Trail {
    float life;                             /* 0x00 */
    VEC3 direction;                         /* 0x04 */
    Moby *moby;                             /* 0x10 */
    const TrailConfig *config;              /* 0x14 */
} Trail;

extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern float fabsf(float x);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, int unused, float u0, float u1, float v0, float v1);
extern int func_L14_10AA10(Moby *self, VEC4 from, VEC4 to);
extern void func_L14_10AF38(Moby *self, const MATRIX4 *matrix);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

/* Completes an upright matrix around its forward axis. */
static __inline__ void BuildBasis(MATRIX4 *m, const VEC3 *up)
{
    Cross(&m->right, up, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, (const VEC3 *)&m->forward, &m->right);
    m->up.w = 0.0f;
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

/* Draws a square white card with the whole texture of a particle system. */
static __inline__ void DrawCard(float x, float y, float z, float size, const PAR_Group *group)
{
    VEC3 pos;
    float first = 0.0f;                     /* the edges of the texture */
    float last = 1.0f;

    SetVec3(&pos, x, y, z);
    DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system), size, size, 0xFFFFFFFF, 0, first, last, first, last);
}

int func_L14_10AFB0(Moby *self, VEC4 from, VEC4 to, float length)
{
    Moby *owner;
    VEC4 delta;
    CollSurfaceInfo info;
    float distance;

    Subtract(&delta, &to, &from);
    owner = self->state->owner;
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, (const VEC3 *)&from, (const VEC3 *)&self->matrix.right, length, 0x28, 0, 0, 0)) {
        if (info.type != 2 || info.moby != owner) {
            VEC4 step;
            MATRIX4 matrix;

            Scale(&step, &delta, distance * 0.85f);
            Add(&self->matrix.pos, &from, &step);
            func_L14_10AA10(self, from, to);
            Copy4(&matrix.pos, &self->matrix.pos);
            Copy3(&matrix.forward, &info.normal);
            BuildBasis(&matrix, &G_UpVector);
            func_L14_10AF38(self, &matrix);
            return 1;
        }
    }
    if (func_L14_10AA10(self, from, to)) {
        MATRIX4 matrix;

        Copy4(&matrix.pos, &self->matrix.pos);
        Negate(&matrix.forward, &self->matrix.right);
        Normalize(&matrix.forward);
        BuildBasis(&matrix, &G_UpVector);
        func_L14_10AF38(self, &matrix);
        return 1;
    }
    return 0;
}

int func_L14_10B490(void *unused, int maxCards, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render = context->render;
    int cardsLeft = maxCards >> 1;
    float limitX = render->limitX;
    float limitY = render->limitY;
    float scaleX = render->scaleX;
    float scaleY = render->scaleY;
    float m00 = render->m[0][0];
    float m01 = render->m[0][1];
    float m03 = render->m[0][3];
    float m10 = render->m[1][0];
    float m11 = render->m[1][1];
    float m13 = render->m[1][3];
    float m20 = render->m[2][0];
    float m21 = render->m[2][1];
    float m23 = render->m[2][3];
    float m30 = render->m[3][0];
    float m31 = render->m[3][1];
    float m33 = render->m[3][3];
    PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        Trail *p = (Trail *)block->data + block->first;
        Trail *end = p + block->count;

        do {
            float life = p->life;
            const TrailConfig *config = p->config;

            if (life <= 0.0f || ((p->moby->flags >> 1) & 3) != 0) {
                end--;
                *p = *end;
            } else {
                const Moby *moby = p->moby;
                float dirX = p->direction.x;
                float dirY = p->direction.y;
                float dirZ = p->direction.z;
                int cards;
                float spacing, fade, size, sizeStep, x, y, z, stepX, stepY, stepZ;

                p->life = life - config->decay;
                fade = Min(config->fadeRate * life, 1.0f);
                size = config->size * fade;
                sizeStep = config->sizeStep * fade;
                spacing = config->spacing;
                cards = config->numCards;
                if (life > 0.975f) {
                    cards /= 2;
                }
                if (cardsLeft < cards) {
                    end = p;
                    break;
                }
                cardsLeft -= cards;
                x = moby->matrix.pos.x;
                y = moby->matrix.pos.y;
                z = moby->matrix.pos.z;
                stepX = dirX * spacing;
                stepY = dirY * spacing;
                stepZ = dirZ * spacing;
                while (1) {
                    float sx, sy, w, inv, extent, dx, dy;

                    /* Skip the card when it is behind the camera or completely off screen. */
                    do {
                        sx = x * m00 + y * m10 + z * m20 + m30;
                        sy = x * m01 + y * m11 + z * m21 + m31;
                        w = x * m03 + y * m13 + z * m23 + m33;
                        if (w < 0.1f) goto skip;
                        inv = 1.0f / w;
                        dx = sx * inv;
                        dy = sy * inv;
                        extent = size * inv;
                        dx = fabsf(dx);
                        dy = fabsf(dy);
                        dx -= scaleX * extent;
                        dy -= scaleY * extent;
                        if (limitX < dx || limitY < dy) goto skip;
                    } while (0);
                    DrawCard(x, y, z, size, group);
                skip:
                    if (--cards == 0) {
                        break;
                    }
                    size += sizeStep;
                    x += stepX;
                    y += stepY;
                    z += stepZ;
                }
                p++;
            }
        } while (p != end);
        block->count = end - ((Trail *)block->data + block->first);
    }
    return 0;
}
