/* PowerupAmmo_InitBounce__FP4Mobyb -- 756 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the bounce of an ammo pickup: picks a random launch velocity that lands
 * on walkable ground, or scales the given one, and finds the height to fall.
 */
typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    VEC3 normal;    /* 0x00 */
    char pad_0C[4];
    void *moby;     /* 0x10 */
    int type;       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct {
    VEC3 velocity;    /* 0x00 */
    float speed;      /* 0x0C */
    float fallHeight; /* 0x10 */
} PowerupAmmoParams;

typedef struct {
    float time; /* 0x00 */
} PowerupAmmoState;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                  /* 0x30 */
    char pad_3C[9];
    unsigned char mode;        /* 0x45 */
    char pad_46[0xE];
    PowerupAmmoParams *params; /* 0x54 */
    PowerupAmmoState *state;   /* 0x58 */
    char pad_5C[0x14];
    int target;                /* 0x70 */
} Moby;

typedef struct {
    int value;
} FrameCounter;

extern FrameCounter D_L01_0026C724;
extern float D_L01_002D7CC4;
extern int rand(void);
extern int MOBYCOLL_CollideParabolaWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffii(
    float *time, VEC3 *hit, CollSurfaceInfo *info, const VEC3 *pos, const VEC3 *velocity, const VEC3 *gravity,
    float start, float end, int mask, int flags);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *distance, CollSurfaceInfo *info, const VEC3 *pos, float length, int mask, int flags);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ int FindGround(float *distance, const VEC3 *pos)
{
    VEC3 start;
    CollSurfaceInfo info;

    Copy(&start, pos);
    start.y += 0.2f;
    return MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(distance, &info, &start,
                                                                             start.y - D_L01_002D7CC4, 0x838, 0);
}

int PowerupAmmo_InitBounce__FP4Mobyb(Moby *self, int pickVelocity)
{
    PowerupAmmoParams *params = self->params;
    PowerupAmmoState *state = self->state;
    int i;

    if (pickVelocity) {
        for (i = 0; i < 10; i++) {
            int quadrant;

            params->velocity.y = RandomFloat(4.0f, 2.0f);
            params->velocity.x = RandomFloat(1.0f, 2.5f);
            params->velocity.z = RandomFloat(1.0f, 2.5f);
            quadrant = D_L01_0026C724.value & 3;
            if (quadrant == 1 || quadrant == 2) {
                params->velocity.x = -params->velocity.x;
            }
            if (quadrant == 2 || quadrant == 3) {
                params->velocity.z = -params->velocity.z;
            }
            {
                VEC3 hit;
                CollSurfaceInfo info;
                VEC3 gravity = { 0.0f, -9.8f, 0.0f };
                float time;

                if (MOBYCOLL_CollideParabolaWithWorld__FPfP4VEC3P15CollSurfaceInfoPC4VEC3N23ffii(
                        &time, &hit, &info, &self->pos, &params->velocity, &gravity, 0.0f, 2.0f, 0x4038, 0x4000) &&
                    info.normal.y >= 0.7f) {
                    params->fallHeight = self->pos.y - hit.y;
                    self->mode = 1;
                    state->time = 0.0f;
                    return 1;
                }
            }
        }
    } else {
        params->velocity.x *= params->speed;
        params->velocity.y *= params->speed;
        params->velocity.z *= params->speed;
    }
    params->speed = 0.0f;
    params->fallHeight = 0.0f;
    self->target = 0;
    if ((unsigned char)FindGround(&params->fallHeight, &self->pos) && params->fallHeight < 3.5f) {
        params->fallHeight -= 0.2f;
        self->mode = 1;
        state->time = 0.0f;
        return 1;
    }
    state->time = 0.0f;
    self->mode = 2;
    return 0;
}
