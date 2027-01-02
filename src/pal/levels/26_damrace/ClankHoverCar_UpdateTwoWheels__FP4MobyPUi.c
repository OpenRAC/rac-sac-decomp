/* ClankHoverCar_UpdateTwoWheels__FP4MobyPUi -- 1116 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the two-wheel trick of the hover car: a shoulder button with jump tips the
 * car to that side, or rolls it in the air, and the stand lasts while they are held.
 */

typedef struct PLAYER {
    char pad_00[0x94];
    unsigned int buttons;                   /* 0x94 */
    unsigned int pressed;                   /* 0x98 */
} PLAYER;

typedef struct HoverCar {
    char pad_00[0x1E];
    unsigned char onGround;                 /* 0x1E */
    char pad_1F[0x41];
    float rollSpeed;                        /* 0x60 */
    float rollAngle;                        /* 0x64 */
    char pad_68[0xC];
    int flags;                              /* 0x74 */
    char pad_78[0x7C];
    unsigned int anim;                      /* 0xF4 */
    char pad_F8[0xE4];
    int timer;                              /* 0x1DC */
    char pad_1E0[0x1C];
    unsigned char onRails;                  /* 0x1FC */
    char pad_1FD[3];
    float unk_200;                          /* 0x200 */
} HoverCar;

typedef struct Moby {
    char pad_00[0x58];
    HoverCar *state;                        /* 0x58 */
} Moby;

#define BUTTON_JUMP 0x20

enum {
    ANIM_IDLE = 1,
    ANIM_LEFT_START = 9,
    ANIM_LEFT_HOLD = 10,
    ANIM_LEFT_END = 11,
    ANIM_RIGHT_START = 12,
    ANIM_RIGHT_HOLD = 13,
    ANIM_RIGHT_END = 14,
    ANIM_ROLL_LEFT = 15,
    ANIM_ROLL_RIGHT = 16
};

extern PLAYER *g_pActivePlayer;
extern int CONTROLLER_GetWorldButtonL__FUi(unsigned int buttons);
extern int CONTROLLER_GetWorldButtonR__FUi(unsigned int buttons);
extern void ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(Moby *moby, unsigned int anim, float blend);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int loop);
extern void HUDMOOTATOR_SetCaptionID__FUi(unsigned int id);
extern void HUDMOOTATOR_Refresh__FfUcf(float value, unsigned char slot, float speed);

void ClankHoverCar_UpdateTwoWheels__FP4MobyPUi(Moby *moby, unsigned int *buttons)
{
    HoverCar *car = moby->state;
    unsigned int held;
    unsigned int pressed;

    if (car->flags & 1) {
        return;
    }
    held = *buttons;
    pressed = g_pActivePlayer->pressed;

    switch (car->anim) {
    case 1:
    case 4:
    case 5:
        if ((CONTROLLER_GetWorldButtonL__FUi(pressed) && (held & BUTTON_JUMP)) ||
            (CONTROLLER_GetWorldButtonL__FUi(held) && (pressed & BUTTON_JUMP))) {
            *buttons &= ~BUTTON_JUMP;
            if (car->onGround) {
                ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, ANIM_LEFT_START, 0.1f);
            } else {
                ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, ANIM_ROLL_LEFT, 0.1f);
                car->flags |= 0x20;
                car->rollSpeed = 8.0f * (1.0f / 25.0f);
                car->rollAngle = 0.0f;
            }
        } else if ((CONTROLLER_GetWorldButtonR__FUi(pressed) && (held & BUTTON_JUMP)) ||
                   (CONTROLLER_GetWorldButtonR__FUi(held) && (pressed & BUTTON_JUMP))) {
            *buttons &= ~BUTTON_JUMP;
            if (car->onGround) {
                ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, ANIM_RIGHT_START, 0.1f);
            } else {
                ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, ANIM_ROLL_RIGHT, 0.1f);
                car->flags |= 0x20;
                car->rollSpeed = -8.0f * (1.0f / 25.0f);
                car->rollAngle = 0.0f;
            }
        }
        break;
    case ANIM_LEFT_START:
        *buttons &= ~BUTTON_JUMP;
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            if (!car->onRails && !(CONTROLLER_GetWorldButtonL__FUi(held) && (held & BUTTON_JUMP))) {
                ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, ANIM_LEFT_END, 0.1f);
            } else {
                car->timer = 50;
                ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, ANIM_LEFT_HOLD, 0.1f);
                HUDMOOTATOR_SetCaptionID__FUi(0x1225);
            }
        }
        break;
    case ANIM_RIGHT_START:
        *buttons &= ~BUTTON_JUMP;
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            if (!car->onRails && !(CONTROLLER_GetWorldButtonR__FUi(held) && (held & BUTTON_JUMP))) {
                ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, ANIM_RIGHT_END, 0.1f);
            } else {
                car->timer = 50;
                ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, ANIM_RIGHT_HOLD, 0.1f);
                HUDMOOTATOR_SetCaptionID__FUi(0x1225);
            }
        }
        break;
    case ANIM_LEFT_HOLD:
        *buttons &= ~BUTTON_JUMP;
        if (--car->timer <= 0 ||
            (!car->onRails && !(CONTROLLER_GetWorldButtonL__FUi(held) && (held & BUTTON_JUMP)))) {
            HUDMOOTATOR_Refresh__FfUcf(car->timer / 50.0f, 2, 0.0001f);
            car->timer = 0;
            ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, ANIM_LEFT_END, 0.1f);
        } else {
            HUDMOOTATOR_Refresh__FfUcf(car->timer / 50.0f, 2, 0.0001f);
        }
        break;
    case ANIM_RIGHT_HOLD:
        *buttons &= ~BUTTON_JUMP;
        if (--car->timer <= 0 ||
            (!car->onRails && !(CONTROLLER_GetWorldButtonR__FUi(held) && (held & BUTTON_JUMP)))) {
            HUDMOOTATOR_Refresh__FfUcf(car->timer / 50.0f, 2, 0.0001f);
            car->timer = 0;
            ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, ANIM_RIGHT_END, 0.1f);
        } else {
            HUDMOOTATOR_Refresh__FfUcf(car->timer / 50.0f, 2, 0.0001f);
        }
        break;
    case ANIM_LEFT_END:
    case ANIM_RIGHT_END:
    case ANIM_ROLL_LEFT:
    case ANIM_ROLL_RIGHT:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(moby, ANIM_IDLE, 0.1f);
            car->unk_200 = 0.5f;
            car->onRails = 0;
            car->timer = 0;
        }
        break;
    }
}
