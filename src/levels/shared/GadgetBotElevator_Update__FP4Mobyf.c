/* GadgetBotElevator_Update__FP4Mobyf -- 804 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the elevator up or down, driven by the player's wheel or by its
 * widgets and triggers, and carries the wheel and the gadget bots standing on
 * it. Stops the movement sound when it is at rest.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Trigger Trigger;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x8];
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    char pad_5C[0x8];
    int flags;                  /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                /* 0x0C */
    char pad_10[0x2C];
    unsigned int count;         /* 0x3C */
} MobyType;

typedef struct ElevatorParams {
    float height;               /* 0x00 */
    Moby *wheel;                /* 0x04 */
    Moby *upWidget;             /* 0x08 */
    Moby *downWidget;           /* 0x0C */
    Trigger *upTrigger;         /* 0x10 */
    Trigger *downTrigger;       /* 0x14 */
} ElevatorParams;

typedef struct ElevatorState {
    char pad_00[0x8];
    float offset;               /* 0x08 */
    unsigned int sound;         /* 0x0C */
} ElevatorState;

extern void MOBY_Moved__FP4Moby(Moby *moby);
extern Moby *GadgetBot_IsPlayerInWheel__Fv(void);
extern Moby *GadgetBot_GetPlayer__Fv(void);
extern int GadgetBot_GetWheelSpeed__FP4MobyPf(Moby *bot, float *speed);
extern int GadgetBotWidgetShared_IsActive__FP4Moby(Moby *widget);
extern int GAMETARGET_CheckInsideTrigger__FPC7Trigger(const Trigger *trigger);
extern int GadgetBotElevator_CanMove__FP4Mobyb(Moby *self, int up);
extern void GadgetBotWheel_SetCanMoveFunction__FP4MobyPFP4Mobyb_bT0(Moby *wheel, int (*canMove)(Moby *, int), Moby *owner);
extern void GadgetBot_KickPlayerOutOfWheel__Fv(void);
extern void GadgetBotElevator_Moved__FP4Moby(Moby *self);
extern MobyType *GadgetBot_GetType__Fv(void);
extern Moby *MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory(const VEC3 *pos, float length, int a, int b, int c, int category);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);

static __inline__ unsigned char IsPresent(const Moby *moby)
{
    return moby->flags & 1;
}

static __inline__ int IsNearlyZero(float value)
{
    return __builtin_fabsf(value) <= 0.00001f;
}

static __inline__ void StopMoveSound(ElevatorState *state)
{
    if (state->sound != 0) {
        SOUND_StopPositionalSound__FUib(state->sound, 1);
        state->sound = 0;
    }
}

static __inline__ void CopyVector(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void GadgetBotElevator_Update__FP4Mobyf(Moby *self, float dt)
{
    ElevatorParams *params = self->params;
    ElevatorState *state = self->state;
    Moby *wheel = params->wheel;
    float speed;
    float wheelSpeed;
    unsigned char atRest;

    if (self->phase == 0) {
        if (wheel != 0)
            MOBY_Moved__FP4Moby(wheel);
        self->phase = 1;
    }

    speed = 0.0f;
    if (GadgetBot_IsPlayerInWheel__Fv() == wheel &&
        GadgetBot_GetWheelSpeed__FP4MobyPf(GadgetBot_GetPlayer__Fv(), &wheelSpeed)) {
        speed = wheelSpeed * 0.016667f;
    } else if ((params->upWidget != 0 && GadgetBotWidgetShared_IsActive__FP4Moby(params->upWidget)) ||
               (params->upTrigger != 0 && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->upTrigger))) {
        speed = 0.016667f;
    } else if ((params->downWidget != 0 && GadgetBotWidgetShared_IsActive__FP4Moby(params->downWidget)) ||
               (params->downTrigger != 0 && GAMETARGET_CheckInsideTrigger__FPC7Trigger(params->downTrigger))) {
        speed = -0.016667f;
    }

    atRest = IsNearlyZero(speed);
    if (!atRest) {
        int up;

        if (wheel != 0)
            GadgetBotWheel_SetCanMoveFunction__FP4MobyPFP4Mobyb_bT0(wheel, GadgetBotElevator_CanMove__FP4Mobyb, self);
        up = speed >= 0.0f;
        if (GadgetBotElevator_CanMove__FP4Mobyb(self, up)) {
            unsigned int i;

            if (up) {
                if (state->offset + speed > params->height) {
                    speed = params->height - state->offset;
                    GadgetBot_KickPlayerOutOfWheel__Fv();
                }
            } else {
                if (state->offset + speed < 0.0f) {
                    speed = -state->offset;
                    GadgetBot_KickPlayerOutOfWheel__Fv();
                }
            }
            state->offset += speed;
            self->pos.y += speed;
            if (wheel != 0) {
                wheel->pos.y += speed;
                MOBY_Moved__FP4Moby(wheel);
            }
            GadgetBotElevator_Moved__FP4Moby(self);

            for (i = 0; i < GadgetBot_GetType__Fv()->count; i++) {
                Moby *bot = &GadgetBot_GetType__Fv()->mobys[i];

                if (IsPresent(bot)) {
                    VEC3 pos;

                    CopyVector(&pos, &bot->pos);
                    pos.y += 0.45f;
                    if (MOBYCOLL_FindMobyWithDownRay__FPC4VEC3fiii25MobyFormCollisionCategory(&pos, 1.45f, 0x29, 1, 0x10, 0) == self) {
                        bot->pos.y += speed;
                        MOBY_Moved__FP4Moby(bot);
                    }
                }
            }
        } else {
            StopMoveSound(state);
        }
    } else {
        StopMoveSound(state);
    }
}
