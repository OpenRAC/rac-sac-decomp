/* PLAYER_UpdateControls__FP6PLAYER -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the active controller into the player's control record: buttons held and
 * pressed, stick position and the stick's direction in the world.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct ControllerData {
    unsigned int buttons;           /* 0x00 */
} ControllerData;

typedef struct PlayerControls {
    VEC4 direction;                 /* 0x00 */
    float strength;                 /* 0x10 */
    unsigned int held;              /* 0x14 */
    unsigned int pressed;           /* 0x18 */
    float stickX;                   /* 0x1C */
    float stickY;                   /* 0x20 */
    unsigned int context;           /* 0x24 */
} PlayerControls;

typedef struct PLAYER {
    char pad_00[0x80];
    PlayerControls controls;        /* 0x80 */
} PLAYER;

extern void *memset(void *dst, int value, unsigned int size);
extern int CONTROLLER_GetActiveContext__Fv(void);
extern ControllerData *CONTROLLER_GetData__FUi(unsigned int context);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int context);
extern int CONTROLLER_GetWorldLx__FPC14ControllerData(const ControllerData *data);
extern int CONTROLLER_GetWorldLy__FPC14ControllerData(const ControllerData *data);
extern float PLAYER_IN_NormalizeJoyVals__Fl(long value);
extern float PLAYER_ControlsGetWorldDir__FP6PLAYER(PLAYER *player);

static __inline__ unsigned int GetButtons(const ControllerData *data)
{
    return data ? data->buttons : 0;
}

/* Any other context is replaced by context 2. */
static __inline__ unsigned int GetPlayerContext(unsigned int active)
{
    if (active == 2 || active == 4) {
        return active;
    }
    return 2;
}

void PLAYER_UpdateControls__FP6PLAYER(PLAYER *self)
{
    unsigned int context;
    ControllerData *data;
    int x;
    int y;

    memset(&self->controls, 0, sizeof(self->controls));
    context = GetPlayerContext(CONTROLLER_GetActiveContext__Fv());
    data = CONTROLLER_GetData__FUi(context);
    self->controls.pressed = CONTROLLER_GetButtonsPressed__FUi(context);
    x = CONTROLLER_GetWorldLx__FPC14ControllerData(data);
    y = CONTROLLER_GetWorldLy__FPC14ControllerData(data);
    self->controls.held = GetButtons(data);
    self->controls.stickX = PLAYER_IN_NormalizeJoyVals__Fl(x);
    self->controls.stickY = PLAYER_IN_NormalizeJoyVals__Fl(y);
    self->controls.context = context;
    self->controls.strength = PLAYER_ControlsGetWorldDir__FP6PLAYER(self);
}
