/* GCS_STREAK_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 1516 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the streaks of a giant battle for one frame and draws each one that is on the screen as a
 * 2D card turned along its movement. The streaks slow down and drift with the scrolling of the
 * battle; the dead ones are removed from their block.
 *
 * Adapted from rac-sac-decomp src/levels/24_giantclank/GCS_SPARK_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext_L24.c.
 */

typedef struct { float x, y, z; } VEC3;

/* The view of the frame: the projection matrix, the camera, then the culling limits. */
typedef struct DRAW_RenderContext {
    float m[4][4];                          /* 0x00 */
    VEC3 right;                             /* 0x40 */
    float pad_4C;
    VEC3 up;                                /* 0x50 */
    float pad_5C;
    char pad_60[0x10];
    VEC3 eye;                               /* 0x70 */
    char pad_7C[0x50];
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

/* How a kind of streak moves. */
typedef struct GCS_StreakConfig {
    char pad_00[0x20];
    float gravity;                          /* 0x20 */
    float length;                           /* 0x24 */
    char pad_28[4];
    float driftGain;                        /* 0x2C */
    float drift;                            /* 0x30 */
} GCS_StreakConfig;

typedef struct GCS_Streak {
    float life;                             /* 0x00 */
    float lifeStep;                         /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 velocity;                          /* 0x14 */
    unsigned int color;                     /* 0x20 */
    float size;                             /* 0x24 */
    const GCS_StreakConfig *config;         /* 0x28 */
} GCS_Streak;

/* The state of the giant battle; only its scrolling speed is used here. */
typedef struct GiantBattle {
    char pad_00[0x44060];
    VEC3 scroll;                            /* 0x44060 */
} GiantBattle;

extern GiantBattle g_gcs;
extern float fabsf(float x);
extern float sqrtf(float x);
extern float atan2f(float y, float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float angle, int index, float u0, float u1, float v0, float v1);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

/* Draws a card turned to a direction on the screen, with the whole texture of a particle system. */
static __inline__ void DrawCard(float x, float y, float z, float length, float width, float dirX, float dirY, unsigned int color, const PAR_Group *group)
{
    VEC3 pos;
    float angle;
    float first = 0.0f;                     /* the edges of the texture */
    float last = 1.0f;

    SetVec3(&pos, x, y, z);
    angle = atan2f(dirY, dirX);
    DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUififfff(0, &pos, PAR_GetSystemMaterial__Fi(group->system), length, width, color, angle, 0, first, last, first, last);
}

void *GCS_STREAK_UpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *data, int unused, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render;
    float rightX, rightY, rightZ, upX, upY, upZ, eyeX, eyeY, eyeZ;
    float scrollX, scrollY, scrollZ;
    float limitX, limitY, scaleX, scaleY;
    float m00, m01, m03, m10, m11, m13, m20, m21, m23, m30, m31, m33;
    PAR_Group *block;

    render = context->render;
    rightX = render->right.x;
    rightY = render->right.y;
    rightZ = render->right.z;
    upX = render->up.x;
    upY = render->up.y;
    upZ = render->up.z;
    eyeX = render->eye.x;
    eyeY = render->eye.y;
    eyeZ = render->eye.z;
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
    scrollX = g_gcs.scroll.x;
    scrollY = g_gcs.scroll.y;
    scrollZ = g_gcs.scroll.z;
    for (block = group->next; block != group; block = block->next) {
        GCS_Streak *first = (GCS_Streak *)block->data + block->first;
        GCS_Streak *end = first + block->count;
        GCS_Streak *p = first;

        do {
            float life = p->life;

            if (life < 0.0f) {
                if (p == first) {
                    first++;
                    p++;
                } else {
                    end--;
                    *p = *end;
                }
            } else {
                const GCS_StreakConfig *config = p->config;
                float drift, velX, velY, velZ, x, y, z, width, length;
                float dx, dy, dz, crossX, crossY, crossZ, crossSq, crossLength, invDistance, inv, dirX, dirY;
                float sx, sy, w, invW, cardW, cardL, extentX, extentY;

                p->life = life - p->lifeStep;
                drift = config->drift + config->driftGain * (1.0f - life);
                p->velocity.y -= config->gravity;
                velX = p->velocity.x + scrollX * drift;
                velY = p->velocity.y + scrollY * drift;
                velZ = p->velocity.z + scrollZ * drift;
                x = p->pos.x + velX;
                y = p->pos.y + velY;
                z = p->pos.z + velZ;
                SetVec3(&p->pos, x, y, z);
                width = p->size * life;
                /* The streak lies across the line of sight and along its movement. */
                dx = x - eyeX;
                dy = y - eyeY;
                dz = z - eyeZ;
                crossX = dy * velZ - dz * velY;
                crossY = dz * velX - dx * velZ;
                crossZ = dx * velY - dy * velX;
                crossSq = crossX * crossX + crossY * crossY + crossZ * crossZ;
                if (crossSq < 1.0f / 1024.0f) goto next;
                invDistance = 1.0f / sqrtf(dx * dx + dy * dy + dz * dz);
                crossLength = sqrtf(crossSq);
                inv = 1.0f / crossLength;
                dirX = inv * (crossX * rightX + crossY * rightY + crossZ * rightZ);
                dirY = inv * (crossX * upX + crossY * upY + crossZ * upZ);
                length = crossLength * invDistance * config->length;
                /* Skip the card when it is behind the camera or completely off screen. */
                do {
                    sx = x * m00 + y * m10 + z * m20 + m30;
                    sy = x * m01 + y * m11 + z * m21 + m31;
                    w = x * m03 + y * m13 + z * m23 + m33;
                    if (w < 0.1f) goto next;
                    invW = 1.0f / w;
                    cardW = width * invW;
                    cardL = length * invW;
                    extentX = fabsf(sx * invW) - fabsf(dirX * (scaleX * cardW)) - fabsf(dirY * (scaleX * cardL));
                    extentY = fabsf(sy * invW) - fabsf(dirY * (scaleY * cardW)) - fabsf(dirX * (scaleY * cardL));
                    if (limitX < extentX || limitY < extentY) goto next;
                } while (0);
                DrawCard(x, y, z, length, width, dirX, dirY, p->color, group);
            next:
                p++;
            }
        } while (p != end);
        block->count = end - first;
        block->first = first - (GCS_Streak *)block->data;
    }
    return 0;
}
