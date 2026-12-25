/* GCSPICKUP_PickupUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext -- 668 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws every pickup of a group that is on the screen as a rotated 2D card. The
 * vertices go through the card function, so none are written to the buffer.
 * The card that this function returns is not used.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float m[4][4]; } MATRIX4;

/* The view of the frame: the projection matrix, then the culling limits. */
typedef struct DRAW_RenderContext {
    MATRIX4 projection;                     /* 0x00 */
    char pad_40[0x8C];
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

typedef struct GCSPICKUP_Pickup {
    float field_00;                         /* 0x00 */
    VEC3 pos;                               /* 0x04 */
    char pad_10[0x18];
    float cosA;                             /* 0x28: scaled by the size */
    float sinA;                             /* 0x2C */
    char pad_30[8];
} GCSPICKUP_Pickup;

extern float fabsf(float x);
extern unsigned int PAR_GetSystemMaterial__Fi(int system);
extern void *DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(const DRAW_RenderContext *render, const VEC3 *pos, unsigned int material, float halfW, float halfH, unsigned int color, float cosA, float sinA, int unused, float u0, float u1, float v0, float v1);

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void *GCSPICKUP_PickupUpdateAndTesselate__FPviPC9PAR_GroupPC29PAR_UpdateAndTesselateContext(void *data, int count, const PAR_Group *group, const PAR_UpdateAndTesselateContext *context)
{
    const DRAW_RenderContext *render = context->render;
    float limitX = render->limitX;
    float limitY = render->limitY;
    float scaleX = render->scaleX;
    float scaleY = render->scaleY;
    float m00 = render->projection.m[0][0];
    float m01 = render->projection.m[0][1];
    float m03 = render->projection.m[0][3];
    float m10 = render->projection.m[1][0];
    float m11 = render->projection.m[1][1];
    float m13 = render->projection.m[1][3];
    float m20 = render->projection.m[2][0];
    float m21 = render->projection.m[2][1];
    float m23 = render->projection.m[2][3];
    float m30 = render->projection.m[3][0];
    float m31 = render->projection.m[3][1];
    float m33 = render->projection.m[3][3];
    float nearW = 0.1f;
    const PAR_Group *block;

    for (block = group->next; block != group; block = block->next) {
        const GCSPICKUP_Pickup *p = (const GCSPICKUP_Pickup *)block->data + block->first;
        const GCSPICKUP_Pickup *end = p + block->count;

        do {
            float x = p->pos.x;
            float y = p->pos.y;
            float z = p->pos.z;
            float cosA = p->cosA;
            float sinA = p->sinA;
            float sx, sy, w, inv, extentX, extentY, screenX, screenY;
            float cosX, cosY, sinX, sinY;

            /* Skip the card when it is behind the camera or completely off screen. */
            do {
                sx = x * m00 + y * m10 + z * m20 + m30;
                sy = x * m01 + y * m11 + z * m21 + m31;
                w = x * m03 + y * m13 + z * m23 + m33;
                if (w < nearW) goto next;
                inv = 1.0f / w;
                extentX = scaleX * inv;
                extentY = scaleY * inv;
                cosX = cosA * extentX;
                sinX = sinA * extentX;
                sinY = sinA * extentY;
                cosY = cosA * extentY;
                screenX = fabsf(sx * inv) - fabsf(cosX) - fabsf(sinX);
                screenY = fabsf(sy * inv) - fabsf(sinY) - fabsf(cosY);
                if (limitX < screenX || limitY < screenY) goto next;
            } while (0);
            {
                VEC3 pos;

                SetVec3(&pos, x, y, z);
                DRAW_Draw2DRotatedCardUV__FPC18DRAW_RenderContextPC4VEC3UiffUiffiffff(0, &pos, PAR_GetSystemMaterial__Fi(group->system),
                    1.0f, 1.0f, 0xFFFFFFFF, cosA, sinA, 0, 0.0f, 1.0f, 0.0f, 1.0f);
            }
        next:
            p++;
        } while (p != end);
    }
    return 0;
}
