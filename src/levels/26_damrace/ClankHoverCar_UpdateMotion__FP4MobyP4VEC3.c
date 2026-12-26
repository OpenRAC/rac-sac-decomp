/* ClankHoverCar_UpdateMotion__FP4MobyP4VEC3 -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the pad into steering and throttle, keeps the last ones while the car
 * spins out, and moves the hover car with them.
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

typedef struct HoverCar {
    char pad_00[0x1FC];
    unsigned char noSteering;               /* 0x1FC */
} HoverCar;

typedef struct Moby {
    char pad_00[0x58];
    HoverCar *state;                        /* 0x58 */
} Moby;

extern float D_L26_002037A8;
extern float D_L26_002037AC;
extern int ClankHoverCar_IsSpinningOut__FP4Moby(struct Moby *moby);
extern void ClankHoverCar_UpdateTwoWheels__FP4MobyPUi(struct Moby *moby, unsigned int *buttons);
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

/* The sticks of the player, by reference. */
static __inline__ const float *StickX(const PLAYER *player)
{
    return &player->stickX;
}

static __inline__ const float *StickY(const PLAYER *player)
{
    return &player->stickY;
}

void ClankHoverCar_UpdateMotion__FP4MobyP4VEC3(struct Moby *moby, VEC3 *motion)
{
    HoverCar *car = moby->state;
    PLAYER *player = g_pActivePlayer;
    unsigned int buttons;
    float steer;
    float throttle;

    PLAYER_UpdateControls__FP6PLAYER(player);
    buttons = player->buttons;
    steer = *StickX(player);
    throttle = MinValue(*StickY(player) * 2.0f + 1.0f, 1.0f);
    if (buttons & 8)
        throttle = -1.0f;
    if (car->noSteering)
        steer = 0.0f;
    else if (CONTROLLER_GetWorldButtonRight__FUi(buttons))
        steer = -1.0f;
    else if (CONTROLLER_GetWorldButtonLeft__FUi(buttons))
        steer = 1.0f;
    if (ClankHoverCar_IsSpinningOut__FP4Moby(moby)) {
        steer = D_L26_002037A8;
        throttle = D_L26_002037AC;
    } else {
        D_L26_002037A8 = steer;
        D_L26_002037AC = throttle;
    }
    ClankHoverCar_UpdateTwoWheels__FP4MobyPUi(moby, &buttons);
    ClankVehicle_UpdateMotion__FP4MobyP4VEC3ffUi(moby, motion, steer, throttle, buttons);
    ClankVehicleHover_UpdateEngineSound__FP4Moby(moby);
}
