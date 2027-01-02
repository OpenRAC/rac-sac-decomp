/* EnemyDropship_UpdateNormal__FP4Moby -- 320 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Flies the dropship along with the player: it speeds up or slows down to stay
 * almost half a second ahead, and keeps its height over the ground.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    struct DropshipState *state;    /* 0x58 */
} Moby;

typedef struct DropshipState {
    char pad_000[0x19C];
    float hoverHeight;              /* 0x19C */
    int field_1A0;                  /* 0x1A0 */
    float speed;                    /* 0x1A4 */
    float speedChange;              /* 0x1A8 */
} DropshipState;

extern Moby *g_cvPMoby;
extern float ClankVehicle_GetSpeed__FPC4Moby(const Moby *moby);
extern void EnemyDropship_HoverOverFloor__FP4VEC3f(VEC3 *pos, float height);

static __inline__ const float *MinRef(const float *a, const float *b) { return *a < *b ? a : b; }
static __inline__ float Min(float a, float b) { return *MinRef(&a, &b); }
static __inline__ float Lerp(float a, float b, float t) { return (b - a) * t + a; }

/* Critically damped spring: rate is the stiffness times the time step, decay its exponential. */
static __inline__ void SpringTo(float *value, float *change, float target, float rate, float decay)
{
    float step;

    *value -= target;
    step = (*change + *value * rate) * decay;
    *value = step + *value * decay;
    *change = step - *value * rate;
    *value += target;
}

void EnemyDropship_UpdateNormal__FP4Moby(Moby *self)
{
    DropshipState *state = self->state;
    Moby *player = g_cvPMoby;
    float speed = ClankVehicle_GetSpeed__FPC4Moby(player);
    float slow = speed * 0.5f;
    float fast = speed * 1.5f;
    float distance = player->pos.z + speed * 12.0f - self->pos.z;
    float t = Min(__builtin_fabsf(distance) * 0.25f, 1.0f);
    float target = distance >= 0.0f ? Lerp(speed, fast, t) : Lerp(speed, slow, t);

    SpringTo(&state->speed, &state->speedChange, target, 7.0f * (1.0f / 25.0f), 0.791889548f);
    self->pos.z += state->speed;
    EnemyDropship_HoverOverFloor__FP4VEC3f(&self->pos, state->hoverHeight);
}
