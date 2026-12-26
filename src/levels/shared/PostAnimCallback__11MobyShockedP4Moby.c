/* PostAnimCallback__11MobyShockedP4Moby -- 1416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the electricity around a shocked character: moves its points, lets sparks fly from
 * them, and draws a jagged ribbon that faces the camera from point to point. After a
 * random time the points jump to other places.
 *
 * The texture moves back by 0x900 for each piece of the ribbon. Its offset is unsigned, so
 * the test against the low end of the range never holds, and an offset that has passed zero
 * is taken for one above the high end; only the low half of the offset is used.
 */


typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;

typedef struct MobyShockedConfig {
    int duration;                           /* 0x00 */
    float width;                            /* 0x04 */
    float widthNoise;                       /* 0x08 */
    float radius;                           /* 0x0C */
    int intervalMin;                        /* 0x10 */
    int intervalMax;                        /* 0x14 */
    unsigned int color;                     /* 0x18 */
    const int *bones;                       /* 0x1C, ends with -1, or none */
} MobyShockedConfig;

typedef struct ShockPoint {
    VEC3 pos;                               /* 0x00 */
    unsigned int bone;                      /* 0x0C */
    float along;                            /* 0x10, place between the parent bone and the bone */
    float sparkTime;                        /* 0x14 */
} ShockPoint;

typedef struct MobyShocked {
    int unk_00;
    int unk_04;
    const struct MobyShockedVtbl *vtable;   /* 0x08 */
    const MobyShockedConfig *config;        /* 0x0C */
    ShockPoint points[7];                   /* 0x10 */
    int interval;                           /* 0xB8 */
    int boneCount;                          /* 0xBC */
    unsigned int texOffset;                 /* 0xC0 */
    unsigned char sparks;                   /* 0xC4 */
    int time;                               /* 0xC8 */
    Moby *moby;                             /* 0xCC */
    Moby *source;                           /* 0xD0 */
    float damage;                           /* 0xD4 */
    int strength;                           /* 0xD8 */
    unsigned int damageFlags;               /* 0xDC */
    struct PLAYER *player;                  /* 0xE0 */
} MobyShocked;

typedef struct CameraMatrix {
    VEC4 rows[3];                           /* 0x00 */
    VEC3 pos;                               /* 0x30 */
} CameraMatrix;

typedef struct STREAK_SphereEmitter {
    VEC3 pos;                               /* 0x00 */
    float radius;                           /* 0x0C */
    float speed;                            /* 0x10 */
    const void *particle;                   /* 0x14 */
} STREAK_SphereEmitter;

/* A point of a ribbon; the top bit of the texture coordinates marks the end of a triangle. */
typedef struct RibbonVertex {
    unsigned int uv;                        /* 0x00 */
    unsigned int color;                     /* 0x04 */
    VEC3 pos;                               /* 0x08 */
} RibbonVertex;

extern const int D_L01_0026CEEC;
extern int D_L01_0026CEF0;
extern const char D_L01_002AEB60[];
extern unsigned char g_cam_HasBeenUpdated;
extern CameraMatrix g_cam_worldMat;

extern int rand(void);
extern float floorf(float x);
extern float sqrtf(float x);
extern unsigned int COLOR_Lerp__FUiUif(unsigned int from, unsigned int to, float t);
extern RibbonVertex *_DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(int count, unsigned int material, const void *ext);
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int system, const STREAK_SphereEmitter *emitter, int count,
    float age, float ageStep);
extern void UpdatePoints__11MobyShocked(MobyShocked *self);
extern void RandomizePoints__11MobyShocked(MobyShocked *self);

static __inline__ int RandomBelow(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ int RandomInt(int min, int max)
{
    return min + RandomBelow(max - min);
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * (1.0f / 2147483648.0f));
}

/* Lets a steady number of sparks per frame fly; the time keeps the part that is left. */
static __inline__ void EmitSparks(int system, const STREAK_SphereEmitter *emitter, float *time, float rate)
{
    float minimum = 0.0f;
    float old = *time;
    float now = old + rate;
    float step = 1.0f / rate;
    float whole = floorf(now);

    if (whole > minimum) {
        EmitParticles__FiPC20STREAK_SphereEmitteriff(system, emitter, (int)whole, (1.0f - old) * step, step);
        *time = now - whole;
    } else {
        *time = now;
    }
}

static __inline__ void SetEmitter(STREAK_SphereEmitter *emitter, const VEC3 *pos, const void *particle)
{
    emitter->pos.x = pos->x;
    emitter->pos.y = pos->y;
    emitter->pos.z = pos->z;
    emitter->radius = 0.0f;
    emitter->speed = 0.0f;
    emitter->particle = particle;
}

static __inline__ const CameraMatrix *GetCamera(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ float InvSqrt(float x)
{
    return 1.0f / sqrtf(x);
}

static __inline__ unsigned int StripEnd(unsigned int uv)
{
    return uv | 0x80000000;
}

/* Brings a value that has left a range back in at the other end. */
static __inline__ void Wrap(unsigned int *value, const unsigned int *low, const unsigned int *high)
{
    if (*value < *low)
        *value = *high - (*low - *value);
    else if (*value > *high)
        *value = *value - *high + *low;
}

#define PUT_VERT(vert, texel, tint, vx, vy, vz) \
    do { \
        RibbonVertex *put = (vert); \
        put->uv = (texel); \
        put->color = (tint); \
        put->pos.x = (vx); \
        put->pos.y = (vy); \
        put->pos.z = (vz); \
    } while (0)

/* A quad as a strip of its own: the first and last corners are doubled to join strips. */
#define PUT_QUAD(verts, tint, uvA, a, uvB, b, uvC, c, uvD, d) \
    do { \
        PUT_VERT(&(verts)[0], uvA, tint, x##a, y##a, z##a); \
        PUT_VERT(&(verts)[1], uvA, tint, x##a, y##a, z##a); \
        PUT_VERT(&(verts)[2], uvB, tint, x##b, y##b, z##b); \
        PUT_VERT(&(verts)[3], uvC, tint, x##c, y##c, z##c); \
        PUT_VERT(&(verts)[4], uvD, tint, x##d, y##d, z##d); \
        PUT_VERT(&(verts)[5], uvD, tint, x##d, y##d, z##d); \
    } while (0)

/* Moves the texture back; it repeats after 0x8000. */
static __inline__ void ScrollBack(unsigned int *offset, unsigned int step)
{
    unsigned int low = 0;
    unsigned int high = 0x8000;

    *offset -= step;
    Wrap(offset, &low, &high);
}

/* The corners of a piece of the ribbon, from (ex, ey, ez) to (sx, sy, sz): both ends are
 * widened at right angles to the piece and to the line of sight. Leaves through the label
 * when the camera looks along the piece. */
#define RIBBON_CORNERS(startWidth, endWidth, skip) \
    do { \
        float widthA, widthB; \
        float dx, dy, dz, vx, vy, vz; \
        float ax, ay, az, bx, by, bz; \
        float ax2, ay2, az2, bx2, by2, bz2; \
        float lenA, lenB, scale, scaleB; \
        widthA = (startWidth); \
        widthB = (endWidth); \
        dx = ex - cx; \
        dy = ey - cy; \
        dz = ez - cz; \
        ax = dy * tz - dz * ty; \
        ay = dz * tx - dx * tz; \
        az = dx * ty - dy * tx; \
        lenA = ax * ax + ay * ay + az * az; \
        if (lenA < 9.53674316e-07f) \
            goto skip; \
        vx = sx - cx; \
        vy = sy - cy; \
        vz = sz - cz; \
        bx = vy * tz - vz * ty; \
        by = vz * tx - vx * tz; \
        bz = vx * ty - vy * tx; \
        lenB = bx * bx + by * by + bz * bz; \
        if (lenB < 9.53674316e-07f) \
            goto skip; \
        scale = widthA * InvSqrt(lenA); \
        ax2 = ax * scale; \
        ay2 = ay * scale; \
        az2 = az * scale; \
        scaleB = widthB * InvSqrt(lenB); \
        bx2 = bx * scaleB; \
        by2 = by * scaleB; \
        bz2 = bz * scaleB; \
        x0 = ex - ax2; \
        y0 = ey - ay2; \
        z0 = ez - az2; \
        x1 = ex + ax2; \
        y1 = ey + ay2; \
        z1 = ez + az2; \
        x2 = sx - bx2; \
        y2 = sy - by2; \
        z2 = sz - bz2; \
        x3 = sx + bx2; \
        y3 = sy + by2; \
        z3 = sz + bz2; \
    } while (0)

void PostAnimCallback__11MobyShockedP4Moby(MobyShocked *self, Moby *moby)
{
    RibbonVertex *vertex;
    float previousNoise;
    int i;

    UpdatePoints__11MobyShocked(self);
    vertex = _DRAW_AllocateMesh__FiUiPC16DRAW_ExtMaterial(36, D_L01_0026CEEC, 0);
    if (vertex == 0)
        return;
    for (i = 0; self->sparks && i < 7; i++) {
        STREAK_SphereEmitter emitter;

        SetEmitter(&emitter, &self->points[i].pos, D_L01_002AEB60);
        EmitSparks(D_L01_0026CEF0, &emitter, &self->points[i].sparkTime, 0.35f);
    }
    previousNoise = 0.0f;
    for (i = 0; i < 6; i++) {
        float noise = RandomRange(-self->config->widthNoise, self->config->widthNoise);
        float brightness = RandomRange(0.0f, 1.0f);
        unsigned int color = COLOR_Lerp__FUiUif(self->config->color & 0xFFFFFF, self->config->color, brightness);
        const CameraMatrix *camera = GetCamera();
        float cx, cy, cz;
        float ex, ey, ez, sx, sy, sz;
        float tx, ty, tz;
        float x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3;
        unsigned int uv, uvA, uvB, uvATop, uvBTop;

        cx = camera->pos.x;
        cy = camera->pos.y;
        cz = camera->pos.z;
        ex = self->points[i + 1].pos.x;
        ey = self->points[i + 1].pos.y;
        ez = self->points[i + 1].pos.z;
        sx = self->points[i].pos.x;
        sy = self->points[i].pos.y;
        sz = self->points[i].pos.z;
        tx = sx - ex;
        ty = sy - ey;
        tz = sz - ez;
        RIBBON_CORNERS(self->config->width + previousNoise, self->config->width + noise, next);
        previousNoise = noise;
        uv = self->texOffset;
        uvA = uv & 0xFFFF;
        uvB = (uv + 0x8000) & 0xFFFF;
        ScrollBack(&self->texOffset, 0x900);
        uvATop = StripEnd(uvA);
        uvBTop = StripEnd(uvB);
        PUT_QUAD(vertex, color, uvA, 0, uvATop, 1, uvB, 2, uvBTop, 3);
        vertex += 6;
    next: ;
    }
    if (--self->interval == 0) {
        self->interval = RandomInt(self->config->intervalMin, self->config->intervalMax);
        RandomizePoints__11MobyShocked(self);
    }
}
