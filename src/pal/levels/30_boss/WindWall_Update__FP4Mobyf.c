/* WindWall_Update__FP4Mobyf -- 996 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame update of the wind wall: raises it and lets its ring grow, pushes
 * the player away with a fading force once the ring has reached him, and
 * removes the wall once it has faded and its sound is over.
 */

typedef struct VEC2 {
    float x, z;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct DRAW_RenderContext DRAW_RenderContext;

typedef struct State {
    int field_00;
} State;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 position;                  /* 0x030 */
    char pad_03C[0x28C];
    VEC3 push;                      /* 0x2C8 */
    char pad_2D4[0x7E4];
    State *state;                   /* 0xAB8 */
    char pad_ABC[0x244];
    State stateD00;                 /* 0xD00 */
} PLAYER;

typedef struct WindWallState {
    char pad_00[0x80];
    float height;                   /* 0x80 */
    char pad_84[0xC];
    float radius;                   /* 0x90 */
    float rise;                     /* 0x94 */
    float fade;                     /* 0x98 */
    unsigned char reachedPlayer;    /* 0x9C */
    char pad_9D[3];
    unsigned int sound;             /* 0xA0 */
} WindWallState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    WindWallState *state;           /* 0x58 */
} Moby;

#define FRAME_TIME (1.0f / 25.0f)

extern PLAYER *g_pActivePlayer;

extern int SOUND_IsDone__FUi(unsigned int handle);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int CONTROLLER_GetActiveContext__Fv(void);
extern float sqrtf(float x);
extern void WindWall_Draw__FPC18DRAW_RenderContextPv(const DRAW_RenderContext *context, void *arg);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(
    void (*callback)(const DRAW_RenderContext *context, void *arg), void *arg, unsigned int flags);

/* Height of the wall while it rises, eased from 0.1 to 2. */
static __inline__ float GetRiseHeight(float t)
{
    if (t <= 0.0001f)
        return 0.1f;
    if (t >= 0.999f)
        return 2.0f;
    return (t * t * -2.0f * t + t * t * 3.0f) * (2.0f - 0.1f) + 0.1f;
}

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

static __inline__ float FlatDistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

static __inline__ float FlatDistance(const VEC3 *a, const VEC3 *b)
{
    return sqrtf(FlatDistanceSquared(a, b));
}

/* Gives a vector the length asked for unless it is almost zero. */
static __inline__ void SetLength(VEC2 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 9.5367431640625e-07f)
        return;
    scale = length / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ void SubtractFlat(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void AddFlat(VEC3 *v, const VEC2 *offset)
{
    v->x += offset->x;
    v->z += offset->z;
}

void WindWall_Update__FP4Mobyf(Moby *self, float dt)
{
    WindWallState *state = self->state;

    if (self->mode == 1) {
        if (SOUND_IsDone__FUi(state->sound))
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    if (self->phase == 0) {
        state->rise += 2.0f * FRAME_TIME;
        if (state->rise > 1.0f)
            state->rise = 1.0f;
        state->height = GetRiseHeight(state->rise);
        if (state->rise >= 1.0f)
            self->phase = 1;
    }

    state->radius += 20.0f * FRAME_TIME;
    if (state->reachedPlayer) {
        PLAYER *player = g_pActivePlayer;

        if ((CONTROLLER_GetActiveContext__Fv() & 2) && player->state != &player->stateD00) {
            float distance = FlatDistance(&g_pActivePlayer->position, &self->position);
            float force = 7.5f * FRAME_TIME;
            float strength;
            VEC2 push;

            if (distance <= 10.0f)
                force = Lerp(42.0f * FRAME_TIME, 7.5f * FRAME_TIME, distance / 10.0f);
            state->fade += 1.0f / (0.75f * 25.0f);
            if (state->fade > 1.0f)
                state->fade = 1.0f;
            strength = Lerp(force, 0.0f, state->fade);
            SubtractFlat(&push, &g_pActivePlayer->position, &self->position);
            SetLength(&push, strength);
            AddFlat(&g_pActivePlayer->push, &push);
        }
        if (state->fade >= 1.0f) {
            self->mode = 1;
            return;
        }
    } else {
        if (FlatDistanceSquared(&g_pActivePlayer->position, &self->position) <= state->radius * state->radius)
            state->reachedPlayer = 1;
    }
    DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(WindWall_Draw__FPC18DRAW_RenderContextPv, self, 0);
}
