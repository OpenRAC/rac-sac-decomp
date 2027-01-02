/* func_L01_12DA40 -- 812 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Update of a streak of the flash of a teleporter that travels: it goes from its origin to
 * its place on the owner, then grows until its time is over. It is drawn from its middle
 * along an axis of the camera.
 *
 * Kept from the original: the length of the streak is set to zero on entry, although
 * every path that uses it gives it a value.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MATRIX4 {
    VEC3 axisX;
    float pad_0C;
    VEC3 axisY;                     /* 0x10 */
    float pad_1C;
    VEC3 axisZ;                     /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
} MATRIX4;

typedef struct FlashConfig {
    unsigned int color;             /* 0x00 */
    float growTime;                 /* 0x04 */
    float fadeTime;                 /* 0x08 */
    float length;                   /* 0x0C */
    float width;                    /* 0x10 */
    float towardCamera;             /* 0x14 */
    float height;                   /* 0x18 */
} FlashConfig;

typedef struct FlashData {
    const MATRIX4 *owner;           /* 0x00 */
    const FlashConfig *config;      /* 0x04 */
    VEC3 pos;                       /* 0x08 */
    VEC3 velocity;                  /* 0x14 */
    VEC3 origin;                    /* 0x20 */
    float rate;                     /* 0x2C */
    float progress;                 /* 0x30 */
    float time;                     /* 0x34 */
    unsigned char stage;            /* 0x38 */
    unsigned char horizontal;       /* 0x39 */
    unsigned char travels;          /* 0x3A */
} FlashData;

typedef struct FlashEnd {
    unsigned int color;             /* 0x00 */
    VEC3 pos;                       /* 0x04 */
    float width;                    /* 0x10 */
} FlashEnd;

typedef struct Flash {
    void (*update)(struct Flash *flash);
    char pad_04[4];
    FlashEnd start;                 /* 0x08 */
    FlashEnd end;                   /* 0x1C */
    FlashData data;                 /* 0x30 */
} Flash;

extern MATRIX4 g_cam_worldMat;
extern void *g_part_updatingPar;
extern void PAR_UnitDestroy__FPv(void *particle);

static __inline__ const MATRIX4 *Camera(void)
{
    return &g_cam_worldMat;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = s * a->x;
    out->y = s * a->y;
    out->z = s * a->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

/* Releases a particle and clears the pointer to it; the one being updated is only marked as gone. */
#define DESTROY_PARTICLE(p) \
    do { \
        if ((p) != 0) { \
            if ((p) == g_part_updatingPar) { \
                g_part_updatingPar = 0; \
            } else { \
                PAR_UnitDestroy__FPv(p); \
            } \
            (p) = 0; \
        } \
    } while (0)

/* Goes from the place where the streak started towards another one. */
static __inline__ void Approach(VEC3 *out, const Flash *flash, const VEC3 *to, float t)
{
    out->x = (to->x - flash->data.origin.x) * t + flash->data.origin.x;
    out->y = (to->y - flash->data.origin.y) * t + flash->data.origin.y;
    out->z = (to->z - flash->data.origin.z) * t + flash->data.origin.z;
}

void func_L01_12DA40(Flash *flash)
{
    FlashData *data = &flash->data;
    const FlashConfig *config = data->config;
    float length = 0.0f;
    VEC3 tmp;

    data->progress += data->rate;
    if (data->stage == 0) {
        VEC3 target;

        if (data->progress > 1.0f) {
            data->progress = 0.0f;
            data->rate = (1.0f / 25.0f) / config->fadeTime;
            data->stage = 1;
            return;
        }
        length = config->length * 0.5f;
        AddScaled(&target, &data->owner->pos, &data->owner->axisY, config->height);
        Approach(&data->pos, flash, &target, data->progress);
    } else {
        float width;

        if (data->progress > 1.0f) {
            DESTROY_PARTICLE(flash);
            return;
        }
        length = Lerp(config->length * 0.5f, config->length, data->progress);
        width = Lerp(config->width * 0.5f, config->width, data->progress);
        flash->end.width = flash->start.width = width;
        Scale(&tmp, &Camera()->axisZ, -config->towardCamera);
        Add(&data->pos, &data->owner->pos, &tmp);
        AddScaled(&data->pos, &data->pos, &data->owner->axisY, config->height);
    }
    if (data->horizontal) {
        Copy(&tmp, &Camera()->axisX);
    } else {
        Copy(&tmp, &Camera()->axisY);
    }
    AddScaled(&flash->start.pos, &data->pos, &tmp, length);
    AddScaled(&flash->end.pos, &data->pos, &tmp, -length);
}
