/* ClankVehicleHover_UpdateMotion__FP4MobyP4VEC3 -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the pad into steering and throttle, moves the hover vehicle with them
 * and updates its engine sound.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
struct Moby;

typedef struct PLAYER {
    char pad_00[0x94];
    unsigned int buttons;                   /* 0x94 */
    unsigned int pressed;                   /* 0x98 */
    float stickX;                           /* 0x9C */
    float stickY;                           /* 0xA0 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern void PLAYER_UpdateControls__FP6PLAYER(PLAYER *player);
extern int CONTROLLER_GetWorldButtonRight__FUi(unsigned int b);
extern int CONTROLLER_GetWorldButtonLeft__FUi(unsigned int b);
extern void ClankVehicle_UpdateMotion__FP4MobyP4VEC3ffUi(struct Moby *moby, VEC3 *motion, float steer, float throttle, unsigned int buttons);
extern void ClankVehicleHover_UpdateEngineSound__FP4Moby(struct Moby *moby);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float MinValue(float a, float b)
{
    return *Min(&a, &b);
}

void ClankVehicleHover_UpdateMotion__FP4MobyP4VEC3(struct Moby *moby, VEC3 *motion)
{
    PLAYER *player = g_pActivePlayer;
    unsigned int buttons;
    float steer;
    float throttle;

    PLAYER_UpdateControls__FP6PLAYER(player);
    buttons = player->buttons;
    steer = player->stickX;
    throttle = MinValue(player->stickY * 2.0f + 1.0f, 1.0f);
    if (buttons & 8)
        throttle = -1.0f;
    if (CONTROLLER_GetWorldButtonRight__FUi(buttons))
        steer = -1.0f;
    else if (CONTROLLER_GetWorldButtonLeft__FUi(buttons))
        steer = 1.0f;
    ClankVehicle_UpdateMotion__FP4MobyP4VEC3ffUi(moby, motion, steer, throttle, buttons);
    ClankVehicleHover_UpdateEngineSound__FP4Moby(moby);
}
