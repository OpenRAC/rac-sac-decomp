/* DamPill_GoToLeak__FP4MobyT0 -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends a pill to a random point on a circle around a leak, claims the leak if
 * the pill is marked for that, and stops the pill's chase.
 * The scaled x and z offsets are stored and then overwritten by their sums with the
 * position the leak refers to, as in the retail code.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct DamPillState {
    char pad_00[0x38];              /* 0x00, the navigation */
    struct Moby *controller;        /* 0x38 */
    struct Moby *leak;              /* 0x3C */
    float roll;                     /* 0x40 */
    unsigned int chaseId;           /* 0x44 */
    unsigned char claimsLeak;       /* 0x48 */
} DamPillState;

typedef struct DamLeakParams {
    struct Moby *target;            /* 0x00 */
} DamLeakParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(void *navigate, const VEC3 *pos, int now);
extern int DamLeak_ClaimPlugged__FP4MobyT0(Moby *leak, Moby *plugger);
extern void EnemyController_StopChase__FP4MobyUi(Moby *controller, unsigned int id);

static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

void DamPill_GoToLeak__FP4MobyT0(Moby *self, Moby *leak)
{
    DamPillState *state = self->state;
    const Moby *center;
    VEC3 target;
    float angle = Random() * 2.0f * 3.14159265f;

    target.x = cosf(angle);
    target.z = sinf(angle);
    target.x *= 2.0f;
    target.z *= 2.0f;
    center = ((DamLeakParams *)leak->params)->target;
    target.x += center->pos.x;
    target.z += center->pos.z;
    target.y = 5.0f;
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(state, &target, 0);
    state->leak = leak;
    if (state->claimsLeak) {
        DamLeak_ClaimPlugged__FP4MobyT0(leak, self);
    }
    if (state->chaseId != 0xFF) {
        EnemyController_StopChase__FP4MobyUi(state->controller, state->chaseId);
    }
    self->mode = 1;
}
