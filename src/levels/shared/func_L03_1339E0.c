/* func_L03_1339E0 -- 500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves an object by one step and tests the ground under it: it sticks to
 * magnetic ground, lands on or hovers over near ground, and falls otherwise.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    VEC3 normal;             /* 0x00 */
    unsigned short flags;    /* 0x0C */
    void *moby;              /* 0x10 */
    int type;                /* 0x14 */
    int unk_18;              /* 0x18 */
    int unk_1C;              /* 0x1C */
} CollSurfaceInfo;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                /* 0x30 */
} Body;

typedef struct {
    char pad_00[0x3C];
    int unk_3C;              /* 0x3C */
    int state;               /* 0x40 */
} FallState;

typedef struct {
    char pad_00[0x2C];
    float hoverHeight;       /* 0x2C */
} FallConfig;

typedef struct {
    int type;                /* 0x00 */
    void *moby;              /* 0x04 */
} GroundInfo;

extern float D_L03_00302A44;
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *height, CollSurfaceInfo *info, const VEC3 *from, float bottom, int flags, int b);
extern void func_L03_132B88(FallState *state, Body *body, const VEC3 *normal);
extern int func_L03_133758(FallState *state, Body *body, const VEC3 *move, const FallConfig *config);

static __inline__ int CanStandOn(const CollSurfaceInfo *info)
{
    return !(unsigned char)(info->flags & 1);
}

static __inline__ void Vec3Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ int CollideDown(float *height, CollSurfaceInfo *info, const VEC3 *from)
{
    return MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(height, info, from, from->y - D_L03_00302A44, 0x838, 0);
}

int func_L03_1339E0(FallState *state, Body *body, const VEC3 *move, const FallConfig *config, GroundInfo *ground)
{
    VEC3 pos;
    CollSurfaceInfo info;
    float height;

    Vec3Add(&pos, &body->pos, move);
    pos.y += 0.3f;
    if (!(unsigned char)CollideDown(&height, &info, &pos) || !CanStandOn(&info)) {
        if (ground != 0)
            ground->type = 0;
        return func_L03_133758(state, body, move, config);
    }
    if (ground != 0) {
        ground->type = info.type;
        ground->moby = info.moby;
    }
    if (info.flags & 4) {
        state->state = 1;
        func_L03_132B88(state, body, &info.normal);
        Vec3Copy(&body->pos, &pos);
        body->pos.y -= height;
        return 1;
    }
    if (height <= 0.6f) {
        Vec3Copy(&body->pos, &pos);
        body->pos.y -= height;
        return 1;
    }
    if (height <= config->hoverHeight + 0.3f) {
        state->unk_3C = 0;
        state->state = 2;
        Vec3Add(&body->pos, &body->pos, move);
        if (ground != 0)
            ground->type = 0;
        return 1;
    }
    if (ground != 0)
        ground->type = 0;
    return func_L03_133758(state, body, move, config);
}
