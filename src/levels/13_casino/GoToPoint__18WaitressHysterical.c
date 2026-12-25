/* GoToPoint__18WaitressHysterical -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs on to the next point of the path and jumps whenever the waitress has
 * just entered one of the two jump areas.
 */

typedef struct VEC3 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
    float w; /* 0xC */
} VEC4;

struct Trigger;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos; /* 0x30 */
    char pad_40[0x14];
    struct WaitressParams *params; /* 0x54 */
    struct WaitressState *state;   /* 0x58 */
} Moby;

typedef struct WaitressParams {
    char pad_00[0x74];
    struct Trigger *jumpAreas[2]; /* 0x74 */
} WaitressParams;

typedef struct WaitressState {
    char pad_00[0x60];
    unsigned char inside[2]; /* 0x60 */
} WaitressState;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby; /* 0x10 */
} StateContext;

typedef struct Navigate {
    char pad_00[0x1C];
    float speed; /* 0x1C */
    char pad_20[4];
    float fallSpeed; /* 0x24 */
    char pad_28[9];
    unsigned char mode; /* 0x31 */
} Navigate;

typedef struct NavigateParams {
    char pad_00[0x18];
    float jumpSpeed;  /* 0x18 */
    float gravity;    /* 0x1C */
    float jumpHeight; /* 0x20 */
} NavigateParams;

typedef struct WaitressHysterical {
    char pad_00[4];
    StateContext *context; /* 0x04 */
    char pad_08[0x10];
    Navigate *navigate;     /* 0x18 */
    NavigateParams *params; /* 0x1C */
} WaitressHysterical;

extern float sqrtf(float x);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const VEC3 *point);
extern void GoToPoint__19EnemyPatrolNavigate(void *self);

static __inline__ void Jump(Navigate *navigate, const NavigateParams *params)
{
    float time = sqrtf(2.0f * params->jumpHeight / params->gravity);

    navigate->speed = params->jumpSpeed;
    navigate->fallSpeed = time * params->gravity;
    navigate->mode = 2;
}

void GoToPoint__18WaitressHysterical(WaitressHysterical *self)
{
    Moby *moby;
    WaitressState *state;
    WaitressParams *params;
    int i;

    GoToPoint__19EnemyPatrolNavigate(self);
    moby = self->context->moby;
    state = moby->state;
    params = moby->params;
    for (i = 0; i < 2; i++) {
        int inside = TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->jumpAreas[i], (VEC3 *)&moby->pos);

        if (inside && !state->inside[i])
            Jump(self->navigate, self->params);
        state->inside[i] = inside;
    }
}
