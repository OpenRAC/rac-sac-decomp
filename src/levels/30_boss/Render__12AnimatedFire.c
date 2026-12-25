/* Render__12AnimatedFire -- 1164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the fire: every card of the 32 batches becomes an upright strip facing
 * the camera, textured with the frame of the 8 by 4 sheet that its batch shows.
 * The up vector is written out in full, so its zeros are multiplied as well.
 * The first and the last vertex of a strip are written twice to join the strips.
 */

typedef struct AnimatedFireCard {
    float x, y, z;                  /* 0x00 */
    float width;                    /* 0x0C */
    float height;                   /* 0x10 */
    unsigned int color;             /* 0x14 */
    struct AnimatedFireCard *next;  /* 0x18 */
    struct AnimatedFireCard *previous; /* 0x1C */
} AnimatedFireCard;

typedef struct AnimatedFire {
    char pad_00[8];
    AnimatedFireCard batches[32];   /* 0x008 */
    int frame;                      /* 0x408 */
    int count;                      /* 0x40C */
    unsigned int material;          /* 0x410 */
} AnimatedFire;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct FireVertex {
    unsigned int uv;                /* 0x00 */
    unsigned int color;             /* 0x04 */
    float x, y, z;                  /* 0x08 */
} FireVertex;

extern MATRIX4 g_cam_worldMat;

extern float sqrtf(float x);
extern FireVertex *DRAW_GetVertexBuffer__Fv(void);
extern unsigned int DRAW_GetVertexBufferSpace__Fv(void);
extern void DRAW_PushMesh__FiUii(int count, unsigned int material, int flags);

#define PUT_VERTEX(vertex, texel, tint, px, py, pz) \
    do { \
        FireVertex *out = (vertex); \
        out->uv = (texel); \
        out->color = (tint); \
        out->x = (px); \
        out->y = (py); \
        out->z = (pz); \
    } while (0)

static __inline__ unsigned int MakeUv(int u, int v)
{
    return u | (v << 16);
}

/* Scales the two side vectors to half the width of the strip. */
#define SCALE_SIDES(width) \
    { \
        scale = (width) * (1.0f / sqrtf(sideSq)); \
        rightX = sideX * scale; \
        rightY = sideY * scale; \
        rightZ = sideZ * scale; \
        topScale = (width) * (1.0f / sqrtf(topSideSq)); \
        topRightX = topSideX * topScale; \
        topRightY = topSideY * topScale; \
        topRightZ = topSideZ * topScale; \
    }

/* Draws an upright strip through (x, z), turned to face the camera; nothing when seen end on. */
#define DRAW_STRIP(card, x, bottomY, topY, z) \
    do { \
        width = (card)->width; \
        dx = (x) - cameraX; \
        dz = (z) - cameraZ; \
        dy = (bottomY) - cameraY; \
        sideX = dy * upZ - dz * upY; \
        sideY = dz * upX - dx * upZ; \
        sideZ = dx * upY - dy * upX; \
        sideSq = sideX * sideX + sideY * sideY + sideZ * sideZ; \
        if (!(sideSq < 9.53674316e-07f)) { \
            topDy = (topY) - cameraY; \
            topSideX = topDy * upZ - dz * upY; \
            topSideY = dz * upX - dx * upZ; \
            topSideZ = dx * upY - topDy * upX; \
            topSideSq = topSideX * topSideX + topSideY * topSideY + topSideZ * topSideZ; \
            if (!(topSideSq < 9.53674316e-07f)) { \
                SCALE_SIDES(width) \
                p0X = (x) - rightX; \
                p0Y = (bottomY) - rightY; \
                p0Z = (z) - rightZ; \
                p1X = (x) + rightX; \
                p1Y = (bottomY) + rightY; \
                p1Z = (z) + rightZ; \
                p2X = (x) - topRightX; \
                p2Y = (topY) - topRightY; \
                p2Z = (z) - topRightZ; \
                p3X = (x) + topRightX; \
                p3Y = (topY) + topRightY; \
                p3Z = (z) + topRightZ; \
                PUT_VERTEX(&vertex[0], uvBottomLeft, (card)->color, p0X, p0Y, p0Z); \
                PUT_VERTEX(&vertex[1], uvBottomLeft, (card)->color, p0X, p0Y, p0Z); \
                PUT_VERTEX(&vertex[2], uvBottomRight, (card)->color, p1X, p1Y, p1Z); \
                PUT_VERTEX(&vertex[3], uvTopLeft, (card)->color, p2X, p2Y, p2Z); \
                PUT_VERTEX(&vertex[4], uvTopRight, (card)->color, p3X, p3Y, p3Z); \
                PUT_VERTEX(&vertex[5], uvTopRight, (card)->color, p3X, p3Y, p3Z); \
                vertex += 6; \
            } \
        } \
    } while (0)

void Render__12AnimatedFire(AnimatedFire *self)
{
    FireVertex *vertex = DRAW_GetVertexBuffer__Fv();
    FireVertex *end = vertex + DRAW_GetVertexBufferSpace__Fv() / sizeof(FireVertex);
    float cameraX = g_cam_worldMat.pos.x;
    float cameraY = g_cam_worldMat.pos.y;
    float cameraZ = g_cam_worldMat.pos.z;
    int drawn = 0;
    int v0 = 0;
    int v1 = 4;
    int row, column;
    int count;

    for (row = 0; row < 4; row++) {
        int u0 = 0;
        int u1 = 2;

        for (column = 0; column < 8; column++) {
            unsigned int uvBottomLeft = MakeUv(u0, v1);
            unsigned int uvBottomRight = MakeUv(u1, v1);
            unsigned int uvTopLeft = MakeUv(u0, v0);
            unsigned int uvTopRight = MakeUv(u1, v0);
            int index = (self->frame + (row * 8 + column)) % 32;
            AnimatedFireCard *card = self->batches[index].next;

            while (card != 0) {
                float x, bottomY, topY, z, width;
                float upX, upY, upZ;
                float dx, dy, topDy, dz;
                float sideX, sideY, sideZ, sideSq;
                float topSideX, topSideY, topSideZ, topSideSq;
                float rightX, rightY, rightZ;
                float topRightX, topRightY, topRightZ;
                float p0X, p0Y, p0Z;
                float p1X, p1Y, p1Z;
                float p2X, p2Y, p2Z;
                float p3X, p3Y, p3Z;
                float scale, topScale;

                drawn++;
                if (end - vertex < 6)
                    goto done;
                x = card->x;
                bottomY = card->y;
                z = card->z;
                topY = bottomY + card->height;
                upX = 0.0f;
                upY = 1.0f;
                upZ = 0.0f;
                DRAW_STRIP(card, x, bottomY, topY, z);
                if (drawn >= self->count)
                    goto done;
                card = card->next;
            }
            u0 = u1;
            u1 += 2;
        }
        v0 = v1;
        v1 += 4;
    }
done:
    count = vertex - DRAW_GetVertexBuffer__Fv();
    if (count != 0)
        DRAW_PushMesh__FiUii(count, self->material, 0);
}
