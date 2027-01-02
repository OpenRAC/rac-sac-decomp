/* FinalBossCircleStrafe_UpdateTargetPos__FP21FinalBossCircleStrafeP4MobyP4VEC3PC27FinalBossCircleStrafeConfig -- 720 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the target position of a boss that circles the player: eases the distance,
 * steps sideways around the player, turns back at the screen edge and picks a new
 * distance, side and duration when the time is up. The European release takes the
 * longer step in the spring but keeps the decay of the USA step, exp(-5).
 *
 * The normalizing helper is adapted from rac-sac-decomp
 * src/levels/26_damrace/EnemyCycle_UpdateNormal__FP4MobyT0PC4VEC3i.c.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC3 pos; /* 0x30 */
    float field_3C; /* 0x3C */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix; /* 0x00 */
} PLAYER;

typedef struct FinalBossCircleStrafe {
    float distance; /* 0x00 */
    float speed; /* 0x04 */
    unsigned char side; /* 0x08 */
    int timer; /* 0x0C */
} FinalBossCircleStrafe;

typedef struct FinalBossCircleStrafeConfig {
    float strafeStep; /* 0x00 */
    int minTime; /* 0x04 */
    int maxTime; /* 0x08 */
    float minDistance; /* 0x0C */
    float maxDistance; /* 0x10 */
} FinalBossCircleStrafeConfig;

extern PLAYER *g_pActivePlayer;

extern float sqrtf(float x);
extern int rand(void);
extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);
extern MATRIX4 *CAMDRIVER_GetWorldMatrix__Fv(void);

static __inline__ void Subtract2D(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ void AddScaled2D(VEC3 *pos, const VEC2 *direction, float scale)
{
    pos->x += direction->x * scale;
    pos->z += direction->y * scale;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Normalizes a vector and returns the length it had. */
static __inline__ float Normalize2D(VEC2 *v)
{
    float one = 1.0f;
    float scale = v->x * v->x + v->y * v->y;
    float length;

    if (scale < 9.5367431640625e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->y = scale * v->y;
    return length;
}

/* One step of a critically damped spring from current towards target. */
static __inline__ float Spring(float current, float target, float *speed)
{
    float change = current - target;
    float step = (*speed + change * (150.0f * (1.0f / 25.0f))) * 0.00673794979f;
    float rest = step + change * 0.00673794979f;

    *speed = step - rest * (150.0f * (1.0f / 25.0f));
    return rest + target;
}

static __inline__ float RandomFloat(float min, float max)
{
    float range = max - min;

    return min + range * (rand() * 4.65661287e-10f);
}

static __inline__ int RandomBelow(int count)
{
    return count ? rand() % count : 0;
}

static __inline__ int RandomInt(int min, int max)
{
    return min + RandomBelow(max - min);
}

static __inline__ unsigned char IsRightOf(const MATRIX4 *m, const VEC2 *offset)
{
    return m->right.x * offset->x + m->right.z * offset->y > 0.0f;
}

void FinalBossCircleStrafe_UpdateTargetPos__FP21FinalBossCircleStrafeP4MobyP4VEC3PC27FinalBossCircleStrafeConfig(FinalBossCircleStrafe *self,
    Moby *moby, VEC3 *targetPos, const FinalBossCircleStrafeConfig *config)
{
    const VEC3 *playerPos = &g_pActivePlayer->matrix.pos;
    VEC2 direction;
    VEC2 side;
    float currentDistance;
    float distance;

    Subtract2D(&direction, playerPos, &moby->matrix.pos);
    currentDistance = Normalize2D(&direction);
    Copy3(targetPos, playerPos);
    distance = Spring(currentDistance, self->distance, &self->speed);
    AddScaled2D(targetPos, &direction, -distance);
    if (self->side) {
        side.x = -direction.y;
        side.y = direction.x;
    } else {
        side.x = direction.y;
        side.y = -direction.x;
    }
    AddScaled2D(targetPos, &side, config->strafeStep);
    if (!GU_IsOnScreen__FPC4VEC3(targetPos)) {
        MATRIX4 *camera = CAMDRIVER_GetWorldMatrix__Fv();
        VEC2 offset;

        Subtract2D(&offset, targetPos, &camera->pos);
        self->side = !IsRightOf(camera, &offset);
    }
    self->timer--;
    if (self->timer <= 0) {
        self->distance = RandomFloat(config->minDistance, config->maxDistance);
        self->timer = RandomInt(config->minTime, config->maxTime);
        self->side = rand() & 1;
    }
}
