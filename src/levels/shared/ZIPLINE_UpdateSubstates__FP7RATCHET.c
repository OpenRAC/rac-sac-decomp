/* ZIPLINE_UpdateSubstates__FP7RATCHET -- 1532 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the player during a zip line ride: blends to the start pose below the
 * handle, then slides along the line with growing speed. Two units before the
 * end the player leaves the line with its last movement as velocity.
 * Substate 2 continues into substate 3. As in the retail code, the offset is
 * cleared before its x, y and z are set, and the vertical velocity is copied
 * and then overwritten with zero.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0510C8.c.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    char pad_00[4];
    const VEC3 *point;          /* 0x04 */
} ZiplineTarget;

typedef struct {
    VEC4 direction;             /* 0x00 */
    VEC4 forward;               /* 0x10 */
    const ZiplineTarget *target; /* 0x20 */
    float length;               /* 0x24 */
} ZiplineParams;

typedef struct Moby {
    char pad_00[0x54];
    const ZiplineParams *params; /* 0x54 */
} Moby;

struct Zipline {
    VEC4 startPos;              /* 0x00 */
    VEC4 startForward;          /* 0x10 */
    const Moby *target;         /* 0x20 */
    int phase;                  /* 0x24 */
    float age;                  /* 0x28 */
    float distance;             /* 0x2C */
    float speed;                /* 0x30 */
};

typedef struct {
    char pad_000[0x30];
    VEC4 pos;                   /* 0x030 */
    char pad_040[0xAC - 0x40];
    VEC4 velocity;              /* 0x0AC */
    char pad_0BC[0xF8 - 0xBC];
    VEC4 forward;               /* 0x0F8 */
    char pad_108[0x134 - 0x108];
    float field_134;            /* 0x134 */
    float field_138;            /* 0x138 */
    int field_13C;              /* 0x13C */
    char pad_140[0x260 - 0x140];
    const Moby *moby;           /* 0x260 */
    char pad_264[0xAB6 - 0x264];
    unsigned short state;       /* 0xAB6 */
    char pad_AB8[2];
    unsigned short substate;    /* 0xABA */
    char pad_ABC[0xAE0 - 0xABC];
    int field_AE0;              /* 0xAE0 */
    char pad_AE4[0xB08 - 0xAE4];
    int field_B08;              /* 0xB08 */
} RATCHET;

extern struct Zipline g_Zipline;

extern void *memset(void *dst, int value, unsigned int size);
extern void ZIPLINE_HandleCamera__FP7RATCHET(RATCHET *ratchet);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

static __inline__ void Clear(void *data, unsigned int size)
{
    memset(data, 0, size);
}

static __inline__ float SmoothStep(const float *start, const float *end, float t)
{
    float square;

    if (t <= 0.0001f)
        return *start;
    if (t >= 0.999f)
        return *end;
    square = t * t;
    return (*end - *start) * (square * -2.0f * t + square * 3.0f) + *start;
}

static __inline__ void SmoothStepVector(VEC3 *d, const VEC3 *start, const VEC3 *end, float t)
{
    d->x = SmoothStep(&start->x, &end->x, t);
    d->y = SmoothStep(&start->y, &end->y, t);
    d->z = SmoothStep(&start->z, &end->z, t);
}

static __inline__ void Copy4(VEC4 *d, const VEC4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void Scale(VEC3 *d, const VEC3 *s, float k)
{
    d->x = k * s->x;
    d->y = k * s->y;
    d->z = k * s->z;
}

static __inline__ void Add(VEC3 *d, const VEC3 *s)
{
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
}

void ZIPLINE_UpdateSubstates__FP7RATCHET(RATCHET *ratchet)
{
    const ZiplineParams *params = g_Zipline.target->params;
    const VEC3 *point = params->target->point;
    VEC4 goal;
    VEC4 offset;
    float t;

    Clear(&offset, sizeof(offset));
    offset.x = point->x;
    offset.y = point->y - 1.5f;
    offset.z = point->z;
    goal = offset;
    switch (ratchet->substate) {
    case 1:
        g_Zipline.age += 1.0f;
        t = g_Zipline.age / 15.0f;
        if (t > 1.0f)
            t = 1.0f;
        SmoothStepVector((VEC3 *)&ratchet->forward, (const VEC3 *)&g_Zipline.startForward, (const VEC3 *)&params->forward, t);
        SmoothStepVector((VEC3 *)&ratchet->pos, (const VEC3 *)&g_Zipline.startPos, (const VEC3 *)&goal, t);
        ZIPLINE_HandleCamera__FP7RATCHET(ratchet);
        if (MOBY_GetMobyAnimTime__FPC4Moby(ratchet->moby) > 0.46666667f) {
            Copy4(&ratchet->pos, &goal);
            Copy4(&ratchet->forward, &params->forward);
            g_Zipline.phase = 2;
            g_Zipline.speed = 0.0f;
        }
        break;
    case 2:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(ratchet->moby, 1))
            g_Zipline.phase = 3;
    case 3:
        ZIPLINE_HandleCamera__FP7RATCHET(ratchet);
        g_Zipline.speed += 0.004f;
        if (g_Zipline.speed > 0.3f)
            g_Zipline.speed = 0.3f;
        Scale((VEC3 *)&offset, (const VEC3 *)&params->direction, g_Zipline.speed);
        Add((VEC3 *)&ratchet->pos, (const VEC3 *)&offset);
        g_Zipline.distance += g_Zipline.speed;
        if (g_Zipline.distance >= params->length - 2.0f) {
            ratchet->state = 4;
            Copy4(&ratchet->velocity, &offset);
            ratchet->field_B08 = 2;
            ratchet->velocity.y = 0.0f;
            ratchet->field_AE0 = 0;
            ratchet->field_138 = ratchet->field_134 = g_Zipline.speed;
            ratchet->field_13C = 0;
        }
        break;
    }
}
