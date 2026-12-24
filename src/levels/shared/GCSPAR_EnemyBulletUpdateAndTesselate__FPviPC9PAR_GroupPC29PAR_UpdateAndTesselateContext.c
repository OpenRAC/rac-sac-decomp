/* GCSPAR_EnemyBulletUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 752 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the enemy bullets of a giant battle, each one as a grey 2D card that grows and
 * brightens with its life. Nothing is moved or removed here. The count of each
 * block is still computed again and stored unchanged, as the retail code does.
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

typedef struct EnemyBulletConfig {
    int field_00;                           /* 0x00 */
    float size;                             /* 0x04 */
} EnemyBulletConfig;

typedef struct EnemyBullet {
    float life;                             /* 0x00 */
    float field_04;                         /* 0x04 */
    VEC3 pos;                               /* 0x08 */
    VEC3 velocity;                          /* 0x14 */
    float fadeRate;                         /* 0x20 */
    const EnemyBulletConfig *config;        /* 0x24 */
} EnemyBullet;

extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(const DRAW_RenderContext *render, const VEC3 *pos,
    unsigned int material, float halfW, float halfH, unsigned int color, int index, float u0, float u1, float v0, float v1);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ float MinFloat(float a, float b)
{
    return (a + b - fabsf(a - b)) * 0.5f;
}

/* Draws a square card with the whole texture of a particle system. */
static __inline__ void DrawCard(float x, float y, float z, float size, unsigned int color, const PAR_Group *group)
{
    VEC3 pos;
    float first = 0.0f;                     /* the edges of the texture */
    float last = 1.0f;

    SetVec3(&pos, x, y, z);
    DRAW_Draw2DCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system), size, size, color, 0, first, last, first, last);
}

static __inline__ unsigned int PackGray(int shade)
{
    return 0xFF000000 | (shade << 16) | (shade << 8) | shade;
}

int GCSPAR_EnemyBulletUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *data, int maxVertices, PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render = context->render;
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
        EnemyBullet *p = (EnemyBullet *)block->data + block->first;
        EnemyBullet *last = p + block->count;

        do {
            float fade = MinFloat(1.0f, p->fadeRate * p->life);
            float size = fade * p->config->size;
            float x = p->pos.x;
            float y = p->pos.y;
            float z = p->pos.z;

            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                float sx = x * m00 + y * m10 + z * m20 + m30;
                float sy = x * m01 + y * m11 + z * m21 + m31;
                float w = x * m03 + y * m13 + z * m23 + m33;
                float inv, screenX, screenY, extent;

                if (w < 0.1f) goto next;
                inv = 1.0f / w;
                screenX = sx * inv;
                screenY = sy * inv;
                extent = size * inv;
                screenX = fabsf(screenX);
                screenY = fabsf(screenY);
                screenX -= scaleX * extent;
                screenY -= scaleY * extent;
                if (limitX < screenX || limitY < screenY) goto next;
            } while (0);
            DrawCard(x, y, z, size, PackGray((int)(fade * 255.9f)), group);
        next:
            p++;
        } while (p != last);
        block->count = last - ((EnemyBullet *)block->data + block->first);
    }
    return 0;
}
