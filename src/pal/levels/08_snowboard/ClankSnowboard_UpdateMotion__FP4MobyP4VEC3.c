/* ClankSnowboard_UpdateMotion__FP4MobyP4VEC3 -- 712 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Reads the pad into steering and throttle, moves the animation mix towards
 * them with a damped spring, runs animations 12 to 14 and moves the board.
 * The vector of the spring's target is cleared before both its fields are written,
 * and the spring speed is stored before it is overwritten with 0 at the target.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

struct Moby;

typedef struct VEC2 { float x, y; } VEC2;

typedef struct SnowboardState {
    char pad_000[0x1E];
    unsigned char onGround;     /* 0x01E */
    char pad_01F[0x31];
    float fallSpeed;            /* 0x050 */
    char pad_054[0x20];
    unsigned int vehicleFlags;  /* 0x074 */
    char pad_078[0x7C];
    float speed;                /* 0x0F4 */
    char pad_0F8[0x64];
    int anim;                   /* 0x15C */
    VEC2 mix;                   /* 0x160 */
    float mixSpeed;             /* 0x168 */
    int flags;                  /* 0x16C */
    int ammo;                   /* 0x170 */
} SnowboardState;

typedef struct Moby {
    char pad_00[0x58];
    SnowboardState *state;      /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x94];
    unsigned int buttons;       /* 0x94 */
    unsigned int pressed;       /* 0x98 */
    float stickX;               /* 0x9C */
    float stickY;               /* 0xA0 */
} PLAYER;

extern struct { PLAYER *player; } g_pActivePlayer;

extern void PLAYER_UpdateControls__FP6PLAYER(PLAYER *player);
extern unsigned int CONTROLLER_GetWorldButtonRight__FUi(unsigned int b);
extern unsigned int CONTROLLER_GetWorldButtonLeft__FUi(unsigned int b);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void ClankSnowboard_SnapToMixedAnim__FP4Moby(Moby *moby);
extern void ClankVehicle_UpdateMotion__FP4MobyP4VEC3ffUi(Moby *moby, VEC3 *motion, float steer, float throttle, unsigned int buttons);
extern void *memset(void *dst, int value, unsigned int size);
extern float sqrtf(float x);
extern void ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(Moby *moby, int anim);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float MinValue(float a, float b)
{
    return *Min(&a, &b);
}

static __inline__ int IsPlaying(const SnowboardState *state, int anim)
{
    return state->anim == anim;
}

/* Critically damped spring over one frame, along the line to the target. */
static __inline__ void SpringTo(VEC2 *pos, float *speed, const VEC2 *target, float step, float decay)
{
    float x = target->x;
    float y = target->y;
    float dx = pos->x - x;
    float dy = pos->y - y;
    float len = sqrtf(dx * dx + dy * dy);
    float moved = (*speed + len * step) * decay;
    float left = moved + len * decay;

    *speed = moved - left * step;
    if (left <= 0.0f) {
        *speed = 0.0f;
        pos->x = x;
        pos->y = y;
    } else {
        float scale = left / len;

        pos->x = x + dx * scale;
        pos->y = y + dy * scale;
    }
}

void ClankSnowboard_UpdateMotion__FP4MobyP4VEC3(Moby *moby, VEC3 *motion)
{
    SnowboardState *state = moby->state;
    PLAYER *player = g_pActivePlayer.player;
    unsigned int buttons;
    float steer;
    float throttle;

    PLAYER_UpdateControls__FP6PLAYER(player);
    buttons = player->buttons;
    steer = player->stickX;
    throttle = MinValue(player->stickY * 2.0f + 1.0f, 1.0f);
    if (buttons & 8) {
        throttle = -1.0f;
    }
    if (CONTROLLER_GetWorldButtonRight__FUi(buttons)) {
        steer = -1.0f;
    } else if (CONTROLLER_GetWorldButtonLeft__FUi(buttons)) {
        steer = 1.0f;
    }
    if (state->flags & 1) {
        steer = 0.0f;
    }
    {
        VEC2 target;

        memset(&target, 0, sizeof(target));
        target.x = steer;
        target.y = throttle;

        SpringTo(&state->mix, &state->mixSpeed, &target, 15.0f * (1.0f / 25.0f), 0.606530666f);
    }
    if ((state->onGround && (state->vehicleFlags & 9) == 8) || (state->vehicleFlags & 0x40)) {
        if (state->anim == 0xC) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
                ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(moby, 0xD);
            }
        } else if (!IsPlaying(state, 0xD)) {
            ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(moby, 0xC);
        }
    } else if (state->anim == 0xC || state->anim == 0xD) {
        ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(moby, 0xE);
    } else if (state->anim == 0xE) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            ClankSnowboard_SnapToMixedAnim__FP4Moby(moby);
        }
    }
    ClankVehicle_UpdateMotion__FP4MobyP4VEC3ffUi(moby, motion, steer, throttle, buttons);
}
