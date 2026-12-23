/* GadgetBot_CollideWithWorld__FP4Mobyff -- 476 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes a gadget bot, taken as a sphere at the given height, out of the world
 * in up to three steps. Returns whether it touched anything.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct BotState {
    char pad_00[0x10];
    short collideFrames;            /* 0x10 */
} BotState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    BotState *state;                /* 0x58 */
} Moby;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
} CollSurfaceInfo;

extern void MOBY_Moved__FP4Moby(Moby *moby);
extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
    VEC3 *hit, CollSurfaceInfo *info, const VEC3 *center, float radius, int mask, int a, int b,
    unsigned int flags, int c);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ int IsNear(float a, float b, float tolerance)
{
    if (!(__builtin_fabsf(a - b) <= tolerance))
        return 0;
    return 1;
}

int GadgetBot_CollideWithWorld__FP4Mobyff(Moby *self, float radius, float height)
{
    int collided = 0;
    unsigned int i;

    self->state->collideFrames = 8;
    for (i = 0; i < 3; i++) {
        VEC3 center;
        CollSurfaceInfo info;
        VEC3 hit;
        float distance;
        unsigned char clear;

        Copy(&center, &self->pos);
        center.y += height;
        distance = MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(
            &hit, &info, &center, radius, 0x28, 0, 0, 0, 1);
        clear = IsNear(distance, radius, 0.00001f);
        if (!clear) {
            VEC3 offset;
            float depth;

            Subtract(&offset, &center, &hit);
            depth = Dot(&info.normal, &offset);
            if (depth >= 0.0f)
                AddScaled(&center, &center, &info.normal, radius - depth);
            else
                AddScaled(&center, &center, &info.normal, radius + radius - depth);
            collided = 1;
            Copy(&self->pos, &center);
            self->pos.y -= height;
        }
    }
    MOBY_Moved__FP4Moby(self);
    return collided;
}
