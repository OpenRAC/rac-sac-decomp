/* RATCHET_UpdateControls__FP6PLAYER -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the buttons and the stick of the player's controller for this frame.
 */

typedef struct Controls {
    char pad_00[0x10];
    float direction;                        /* 0x10 */
    unsigned int held;                      /* 0x14 */
    unsigned int pressed;                   /* 0x18 */
    float stickX;                           /* 0x1C */
    float stickY;                           /* 0x20 */
    int port;                               /* 0x24 */
} Controls;

typedef struct PLAYER {
    char pad_00[0x80];
    Controls controls;                      /* 0x80 */
} PLAYER;

typedef struct ControllerData {
    unsigned int held;                      /* 0x00 */
} ControllerData;

extern void *memset(void *dst, int value, unsigned int size);
extern int CONTROLLER_GetActiveContext__Fv(void);
extern const ControllerData *CONTROLLER_GetData__FUi(unsigned int port);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int port);
extern int CONTROLLER_GetWorldLx__FPC14ControllerData(const ControllerData *data);
extern int CONTROLLER_GetWorldLy__FPC14ControllerData(const ControllerData *data);
extern float PLAYER_IN_NormalizeJoyVals__Fl(long value);
extern float RATCHET_ControlsGetWorldDir__FP7RATCHET(PLAYER *self);

void RATCHET_UpdateControls__FP6PLAYER(PLAYER *self)
{
    int context;
    int port;
    const ControllerData *data;
    int x;
    int y;

    memset(&self->controls, 0, sizeof(Controls));
    context = CONTROLLER_GetActiveContext__Fv();
    port = (context == 2 || context == 4) ? context : 2;
    data = CONTROLLER_GetData__FUi(port);
    self->controls.pressed = CONTROLLER_GetButtonsPressed__FUi(port);
    x = CONTROLLER_GetWorldLx__FPC14ControllerData(data);
    y = CONTROLLER_GetWorldLy__FPC14ControllerData(data);
    self->controls.held = data != 0 ? data->held : 0;
    self->controls.stickX = PLAYER_IN_NormalizeJoyVals__Fl(x);
    self->controls.stickY = PLAYER_IN_NormalizeJoyVals__Fl(y);
    self->controls.port = port;
    self->controls.direction = RATCHET_ControlsGetWorldDir__FP7RATCHET(self);
}
