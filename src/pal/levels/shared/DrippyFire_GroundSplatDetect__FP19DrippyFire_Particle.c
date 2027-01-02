/* DrippyFire_GroundSplatDetect__FP19DrippyFire_Particle -- 1496 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a drop that has fallen through its ground plane back just above it as a splat, with no
 * sideways speed and only a very slow fall; tells whether the drop was moved. The second function
 * updates the drops of a group, with the same ground test, removes those whose time is over, and
 * draws those that are on the screen.
 */

typedef struct { float x, y, z; } VEC3;
struct MATRIX4;

typedef struct DrippyFire_Particle {
    float groundY;                          /* 0x00 */
    float time;                             /* 0x04 */
    float rate;                             /* 0x08 */
    VEC3 pos;                               /* 0x0C */
    VEC3 vel;                               /* 0x18 */
    unsigned int color;                     /* 0x24 */
    unsigned int alpha;                     /* 0x28 */
    float gravity;                          /* 0x2C */
    float size;                             /* 0x30 */
    float cosine;                           /* 0x34 */
    float sine;                             /* 0x38 */
    float spinCosine;                       /* 0x3C */
    float spinSine;                         /* 0x40 */
    float dragXZ;                           /* 0x44 */
    float dragY;                            /* 0x48 */
    const struct MATRIX4 *parent;           /* 0x4C */
} DrippyFire_Particle;

typedef struct PAR_Block {
    struct PAR_Block *prev;                 /* 0x00 */
    struct PAR_Block *next;                 /* 0x04 */
    void *parts;                            /* 0x08 */
    unsigned short first;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short system;                  /* 0x10, in the group header only */
} PAR_Block;

typedef struct ViewInfo {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x8C];
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} ViewInfo;

typedef struct PAR_DrawContext {
    ViewInfo *view;                         /* 0x00 */
} PAR_DrawContext;

typedef struct DRAW_RenderContext DRAW_RenderContext;
typedef struct DRAW_Card DRAW_Card;

extern int rand(void);
extern float atan2f(float y, float x);
extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const struct MATRIX4 *m, const VEC3 *in);

extern DRAW_Card *DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const DRAW_RenderContext *context, const VEC3 *pos,
    unsigned int material, float width, float height, unsigned int color, float angle, int flags,
    float u0, float u1, float v0, float v1);

static __inline__ void VEC_Set(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void VEC_Move(VEC3 *v, float x, float y, float z)
{
    v->x += x;
    v->y += y;
    v->z += z;
}

/* The same test, for the drops of a whole group. */
static __inline__ int SplatOnGround(DrippyFire_Particle *p)
{
    if (p->pos.y < p->groundY) {
        p->pos.y = p->groundY + 0.03f;
        p->vel.x = p->vel.z = 0.0f;
        p->vel.y = -0.06f * (1.0f / 25.0f);
        p->gravity = 0.0f;
        return 1;
    }
    return 0;
}

int DrippyFire_GroundSplatDetect__FP19DrippyFire_Particle(DrippyFire_Particle *p)
{
    if (p->pos.y < p->groundY) {
        p->pos.y = p->groundY + 0.03f;
        p->vel.x = p->vel.z = 0.0f;
        p->vel.y = -0.06f * (1.0f / 25.0f);
        p->gravity = 0.0f;
        return 1;
    }
    return 0;
}

/* Updates the drops of a group, removes those whose time is over and draws those that are on the
   screen. */
static int func_L01_13DE70(const void *unused0, int unused1, PAR_Block *group, PAR_DrawContext *context)
{
/* Projects a card on the screen; jumps to the label when it is behind the camera or off the screen. */
#define SKIP_HIDDEN_CARD(px, py, pz, cosine, sine, size, hidden) \
    do { \
        float x = px * m00 + py * m10 + pz * m20 + m30; \
        float y = px * m01 + py * m11 + pz * m21 + m31; \
        float w = px * m03 + py * m13 + pz * m23 + m33; \
        float inv, scale, screenX, screenY, sizeX, sizeY, x0, y0, x1, y1, edgeX, edgeY; \
        if (w < 0.1f) \
            goto hidden; \
        inv = 1.0f / w; \
        scale = size * inv; \
        screenX = x * inv; \
        screenY = y * inv; \
        sizeX = scaleX * scale; \
        sizeY = scaleY * scale; \
        x0 = cosine * sizeX; \
        y0 = sine * sizeY; \
        x1 = sine * sizeX; \
        y1 = cosine * sizeY; \
        edgeX = fabsf(screenX) - fabsf(x0) - fabsf(x1); \
        edgeY = fabsf(screenY) - fabsf(y0) - fabsf(y1); \
        if (edgeX > limitX || edgeY > limitY) \
            goto hidden; \
    } while (0)

    ViewInfo *view = context->view;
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
    PAR_Block *block;

    for (block = group->next; block != group; block = block->next) {
        DrippyFire_Particle *begin = (DrippyFire_Particle *)block->parts + block->first;
        DrippyFire_Particle *end = begin + block->count;
        DrippyFire_Particle *p = begin;

        do {
            float baseSize;
            float time, size, cosine, sine;
            float worldX, worldY, worldZ;
            unsigned int color;
            float angle;
            VEC3 pos;

            time = p->time;
            if (time < 0.0f) {
                if (p == begin) {
                    begin++;
                    p++;
                    continue;
                }
                end--;
                *p = *end;
                continue;
            }
            p->time = time - p->rate;
            SplatOnGround(p);
            {
                float velX, velY, velZ;
                float drag = p->dragXZ;

                velX = p->vel.x * drag;
                velZ = p->vel.z * drag;
                velY = p->vel.y * p->dragY - p->gravity;
                p->vel.x = velX;
                p->vel.z = velZ;
                p->vel.y = velY;
                VEC_Move(&p->pos, velX, velY, velZ);
                worldX = p->pos.x;
                worldY = p->pos.y;
                worldZ = p->pos.z;
            }
            if (p->parent != 0) {
                VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, p->parent, &p->pos);
                worldX = pos.x;
                worldY = pos.y;
                worldZ = pos.z;
            }
            {
                float ss = p->spinSine;
                float sc = p->spinCosine;
                float c = p->cosine;
                float s = p->sine;
                cosine = sc * c - ss * s;
                sine = sc * s + ss * c;
            }
            baseSize = p->size;
            /* rand() goes up to 2^31. */
            size = baseSize * (rand() * 4.656613e-10f);
            p->cosine = cosine;
            p->sine = sine;
            SKIP_HIDDEN_CARD(worldX, worldY, worldZ, cosine, sine, size, next);
            color = p->color | ((unsigned int)(p->alpha * time) << 24);
            angle = atan2f(sine, cosine);
            VEC_Set(&pos, worldX, worldY, worldZ);
            DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &pos,
                PAR_GetSystemMaterial__Fi(group->system), size, size, color, angle, 0,
                0.0f, 1.0f, 0.0f, 1.0f);
        next:
            p++;
        } while (p != end);
        block->count = end - begin;
        block->first = begin - (DrippyFire_Particle *)block->parts;
    }
    return 0;
}
