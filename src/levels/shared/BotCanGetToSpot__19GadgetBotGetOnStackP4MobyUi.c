/* BotCanGetToSpot__19GadgetBotGetOnStackP4MobyUi -- 424 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether nothing blocks the way from a bot to the given place in the stack.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    VEC3 right;             /* 0x00 */
    float rightW;
    VEC3 up;                /* 0x10 */
    float upW;
    VEC3 forward;           /* 0x20 */
    float forwardW;
    VEC3 pos;               /* 0x30 */
    float posW;
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;            /* 0x00 */
    int unk_0C;
    Moby *moby;             /* 0x10 */
    int type;               /* 0x14 */
    int unk_18[2];
} CollSurfaceInfo;

typedef struct GadgetBotContent {
    char pad_00[0x10];
    Moby *moby;             /* 0x10 */
} GadgetBotContent;

typedef struct GadgetBotGetOnStack {
    void *vtable;           /* 0x00 */
    GadgetBotContent *content; /* 0x04 */
} GadgetBotGetOnStack;

extern Moby *D_L04_00289A14;

extern float sqrtf(float x);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir, float length, int flags, int arg7, int arg8, unsigned int arg9);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Makes v a unit vector and returns its old length (0 if it is too short). */
static __inline__ float Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSq < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(lengthSq);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

unsigned char BotCanGetToSpot__19GadgetBotGetOnStackP4MobyUi(GadgetBotGetOnStack *self, Moby *bot, unsigned int spot)
{
    VEC3 start __attribute__((aligned(16)));
    VEC3 end __attribute__((aligned(16)));
    VEC3 dir __attribute__((aligned(16)));
    CollSurfaceInfo info __attribute__((aligned(16)));
    float distance;
    float length;
    Moby *base;

    start.x = bot->pos.x;
    start.z = bot->pos.z;
    start.y = bot->pos.y + 0.275f;
    base = self->content->moby;
    end.x = base->pos.x;
    end.z = base->pos.z;
    end.y = D_L04_00289A14->pos.y + spot * 0.55f + 0.275f;
    Subtract(&dir, &end, &start);
    length = Normalize(&dir);
    return MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &start, &dir, length, 0x828, 0, 0, 0) ^ 1;
}
