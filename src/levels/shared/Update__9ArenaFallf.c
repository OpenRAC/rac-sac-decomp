/* Update__9ArenaFallf -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a falling enemy down with increasing speed until the ground is reached,
 * then plays the landing animation and reports when it has finished.
 */

typedef struct AnimData {
    int anim;
} AnimData;

typedef struct FallConfig {
    AnimData *fallAnim;         /* 0x00 */
    unsigned int landAnim;      /* 0x04 */
    float gravity;              /* 0x08 */
    float maxSpeed;             /* 0x0C */
} FallConfig;

typedef struct FallData {
    float speed;                /* 0x00 */
    int landed;                 /* 0x04 */
    unsigned char done;         /* 0x08 */
} FallData;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct CollSurfaceInfo {
    int words[8];
} CollSurfaceInfo;

typedef struct BehaviorContext {
    char pad_00[0xC];
    FallData *data;             /* 0x0C */
    Moby *moby;                 /* 0x10 */
} BehaviorContext;

typedef struct ArenaFall {
    char pad_00[0x4];
    BehaviorContext *context;   /* 0x04 */
    char pad_08[0x8];
    FallConfig *config;         /* 0x10 */
} ArenaFall;

extern const VEC3 G_UpVector;

extern int MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(float *distance, CollSurfaceInfo *surface, const VEC3 *origin, float length, int category, int mask, Moby *filter);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);
extern void BlendAnim__13ArenaBehaviorUiffbT4f(ArenaFall *self, unsigned int anim, float speed, float blend, int restart, int loop, float time);
extern void Update__13ArenaBehaviorf(ArenaFall *self, float dt);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = a->x + b->x * t;
    out->y = a->y + b->y * t;
    out->z = a->z + b->z * t;
}

void Update__9ArenaFallf(ArenaFall *self, float dt)
{
    Moby *moby = self->context->moby;
    FallData *data = self->context->data;

    switch (data->landed) {
    case 0: {
        CollSurfaceInfo surface;
        float distance;

        data->speed += self->config->gravity;
        if (data->speed > self->config->maxSpeed)
            data->speed = self->config->maxSpeed;
        if (MOBYCOLL_CollideDownRayWithWorldFilterMoby__FPfP15CollSurfaceInfoPC4VEC3fiiP4Moby(&distance, &surface, &moby->pos, data->speed, 0x838, 0, moby)) {
            AddScaled(&moby->pos, &moby->pos, &G_UpVector, -distance);
            data->landed = 1;
            BlendAnim__13ArenaBehaviorUiffbT4f(self, self->config->landAnim, 1.0f, 0.125f, 0, 1, 0.0f);
        } else {
            AddScaled(&moby->pos, &moby->pos, &G_UpVector, -data->speed);
        }
        break;
    }
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            data->done = 1;
        break;
    }
    Update__13ArenaBehaviorf(self, dt);
}
