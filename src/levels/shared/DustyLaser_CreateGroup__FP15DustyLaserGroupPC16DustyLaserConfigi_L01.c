/* DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi -- 1644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the particle group of a dusty laser and records its config. The
 * second function ages the beams of a group and turns each one into a strip of
 * six vertices that faces the camera. A beam fades out once its moby is gone,
 * scrolls its texture and flickers between the two halves of it. Dead beams are
 * replaced by the last one. The sign of the flicker timer is tested once for
 * each of the two texture edges. A zero is added to the scroll offset of the
 * left edge.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

/* One block of a particle group; the group itself is the list head. */
typedef struct ParBlock {
    struct ParBlock *prev;                  /* 0x00 */
    struct ParBlock *next;                  /* 0x04 */
    void *data;                             /* 0x08 */
    unsigned short start;                   /* 0x0C */
    unsigned short count;                   /* 0x0E */
    unsigned short material;                /* 0x10 */
} ParBlock;

typedef struct DustyLaserConfig {
    float width;                            /* 0x00 */
    char pad_04[0x8];
    float minOnTime;                        /* 0x0C */
    float maxOnTime;                        /* 0x10 */
    float minOffTime;                       /* 0x14 */
    float maxOffTime;                       /* 0x18 */
    float scrollSpeed;                      /* 0x1C */
    float textureLength;                    /* 0x20 */
    int fadeStep;                           /* 0x24 */
} DustyLaserConfig;

typedef struct DustyLaserGroup {
    ParBlock block;                         /* 0x00 */
    const DustyLaserConfig *config;         /* 0x14 */
    unsigned char flag18;                   /* 0x18 */
    unsigned char flag19;                   /* 0x19 */
} DustyLaserGroup;

/* The camera of the frame being drawn. */
typedef struct Camera {
    float m[4][4];                          /* 0x00 */
    char pad_40[0x30];
    VEC3 eye;                               /* 0x70 */
    char pad_7C[0x44];
    float centerX;                          /* 0xC0 */
    float centerY;                          /* 0xC4 */
    float centerZ;                          /* 0xC8 */
    float limitX;                           /* 0xCC */
    float limitY;                           /* 0xD0 */
    float scaleX;                           /* 0xD4 */
    float scaleY;                           /* 0xD8 */
} Camera;

typedef struct TesselateContext {
    const Camera *camera;                   /* 0x00 */
    unsigned int textureSize;               /* 0x04 */
} TesselateContext;

extern void PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(void *group, int count, int mode);
extern int rand(void);
extern float sqrtf(float x);

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct BeamVert {
    float u;                                /* 0x00 */
    float v;                                /* 0x04 */
    unsigned int color;                     /* 0x08 */
    float x;                                /* 0x0C */
    float y;                                /* 0x10 */
    float z;                                /* 0x14 */
} BeamVert;

typedef struct Beam {
    VEC3 start;                             /* 0x00 */
    VEC3 end;                               /* 0x0C */
    float life;                             /* 0x18 */
    float timer;                            /* 0x1C */
    float offTime;                          /* 0x20 */
    float scroll;                           /* 0x24 */
    int unk_28;                             /* 0x28 */
    Moby *moby;                             /* 0x2C */
    unsigned int color;                     /* 0x30 */
    const DustyLaserConfig *config;         /* 0x34 */
    unsigned char fading;                   /* 0x38 */
} Beam;

void DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi(DustyLaserGroup *self,
    const DustyLaserConfig *config, int count)
{
    PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(self, count, 0);
    self->config = config;
    self->flag18 = 0;
    self->flag19 = 0;
}

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + range * ((float)rand() * 4.65661287e-10f);
}

/* Writes one vertex of a strip. */
#define PUT_VERT(out, tu, tv, tint, px, py, pz) \
    do { \
        BeamVert *vert = (out); \
 \
        vert->u = (tu); \
        vert->v = (tv); \
        vert->color = (tint); \
        vert->x = (px); \
        vert->y = (py); \
        vert->z = (pz); \
    } while (0)

/* Computes the corners of a beam: its two ends moved by the beam width to both
 * sides, across the view from the eye. Goes to `skip` when an end is seen
 * exactly along the beam and has no side. */
#define COMPUTE_CORNERS(skip) \
    do { \
        ex = ax - eye->x; \
        ey = ay - eye->y; \
        ez = az - eye->z; \
        sideAX = ey * dz - ez * dy; \
        sideAY = ez * dx - ex * dz; \
        sideAZ = ex * dy - ey * dx; \
        lengthSqA = sideAX * sideAX + sideAY * sideAY + sideAZ * sideAZ; \
        width = config->width; \
        if (lengthSqA < 9.53674316e-07f) { \
            goto skip; \
        } \
        fx = bx - eye->x; \
        fy = by - eye->y; \
        fz = bz - eye->z; \
        sideBX = fy * dz - fz * dy; \
        sideBY = fz * dx - fx * dz; \
        sideBZ = fx * dy - fy * dx; \
        lengthSqB = sideBX * sideBX + sideBY * sideBY + sideBZ * sideBZ; \
        if (lengthSqB < 9.53674316e-07f) { \
            goto skip; \
        } \
        { \
            float scaleA = width * (1.0f / sqrtf(lengthSqA)); \
            float offsetAX = sideAX * scaleA; \
            float offsetAY = sideAY * scaleA; \
            float offsetAZ = sideAZ * scaleA; \
            float scaleB = width * (1.0f / sqrtf(lengthSqB)); \
            float offsetBX = sideBX * scaleB; \
            float offsetBY = sideBY * scaleB; \
            float offsetBZ = sideBZ * scaleB; \
            lowAX = ax - offsetAX; \
            lowAY = ay - offsetAY; \
            lowAZ = az - offsetAZ; \
            highAX = ax + offsetAX; \
            highAY = ay + offsetAY; \
            highAZ = az + offsetAZ; \
            lowBX = bx - offsetBX; \
            lowBY = by - offsetBY; \
            lowBZ = bz - offsetBZ; \
            highBX = bx + offsetBX; \
            highBY = by + offsetBY; \
            highBZ = bz + offsetBZ; \
        } \
    } while (0)

/* Writes the strip of a beam; its first and last vertices are doubled. */
#define PUT_STRIP(out) \
    do { \
        PUT_VERT(&(out)[0], u0, v0, color, lowAX, lowAY, lowAZ); \
        PUT_VERT(&(out)[1], u0, v0, color, lowAX, lowAY, lowAZ); \
        PUT_VERT(&(out)[2], u0, v1, color, highAX, highAY, highAZ); \
        PUT_VERT(&(out)[3], u1, v0, color, lowBX, lowBY, lowBZ); \
        PUT_VERT(&(out)[4], u1, v1, color, highBX, highBY, highBZ); \
        PUT_VERT(&(out)[5], u1, v1, color, highBX, highBY, highBZ); \
    } while (0)

int func_L01_1429E0(BeamVert *verts, int maxVerts, ParBlock *group, const TesselateContext *context)
{
    const VEC3 *eye = &context->camera->eye;
    BeamVert *out = verts;
    BeamVert *end = verts + maxVerts;
    ParBlock *block;

    for (block = group->next; block != group; block = block->next) {
        Beam *p;
        Beam *last;

        if (end - out < block->count * 6) {
            block->count = (end - out) / 6;
            if (block->count == 0) {
                continue;
            }
        }
        p = (Beam *)block->data + block->start;
        last = p + block->count;
        do {
            const DustyLaserConfig *config = p->config;
            float ax, ay, az, bx, by, bz;
            float dx, dy, dz;
            float ex, ey, ez, fx, fy, fz;
            float sideAX, sideAY, sideAZ, sideBX, sideBY, sideBZ;
            float lengthSqA, lengthSqB;
            float width;
            float lowAX, lowAY, lowAZ, highAX, highAY, highAZ;
            float lowBX, lowBY, lowBZ, highBX, highBY, highBZ;
            float u0, u1, v0, v1;
            unsigned int color;

            if (p->life <= 0.0f) {
                *p = *--last;
                continue;
            }
            if (p->moby != 0 && !(p->moby->flags & 1)) {
                p->moby = 0;
                p->fading = 1;
            }
            if (p->fading) {
                int alpha = p->color >> 24;

                alpha -= config->fadeStep;
                if (alpha <= 0) {
                    p->life = 0.0f;
                    alpha = 0;
                }
                p->color = (p->color & 0xFFFFFF) | (alpha << 24);
            }
            p->life -= 1.0f;
            p->scroll += config->scrollSpeed;
            p->timer -= 1.0f;
            if (p->timer < p->offTime) {
                p->timer = RandRange(config->minOnTime, config->maxOnTime);
                p->offTime = -RandRange(config->minOffTime, config->maxOffTime);
            }
            bx = p->end.x;
            ax = p->start.x;
            dx = bx - ax;
            by = p->end.y;
            ay = p->start.y;
            dy = by - ay;
            bz = p->end.z;
            az = p->start.z;
            dz = bz - az;
            COMPUTE_CORNERS(next);
            u0 = 0.0f + p->scroll;
            v0 = p->timer >= 0.0f ? 0.0f : 0.5f;
            u1 = config->textureLength + p->scroll;
            v1 = p->timer >= 0.0f ? 0.5f : 1.0f;
            color = p->color;
            PUT_STRIP(out);
            out += 6;
next:
            p++;
        } while (p != last);
        block->count = last - ((Beam *)block->data + block->start);
    }
    return out - verts;
}
