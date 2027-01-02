/* WeaponPickup_UpdateShowDelivery__FP4Moby -- 1232 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the scene in which a gadget bot delivers a weapon: puts the listener at the
 * camera, lets the player skip the scene once it has been seen, and otherwise moves the
 * bot and the weapon through landing, handing over and leaving.
 *
 * The up axis of the weapon goes through the helper that turns a model by its up axis and
 * its direction; that helper stores the axis back in its own place, which leaves no
 * instruction.
 */

typedef struct Bool { unsigned char value; } Bool;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    const MobyForm *forms;                  /* 0x04 */
} MobyType;

typedef struct Moby {
    VEC3 right;                             /* 0x00 */
    float pad_0C;
    VEC3 up;                                /* 0x10 */
    float pad_1C;
    VEC3 forward;                           /* 0x20 */
    float pad_2C;
    VEC3 pos;                               /* 0x30 */
    float pad_3C;
    const MobyType *type;                   /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x11];
    struct WeaponPickupState *state;        /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

typedef struct WeaponPickupState {
    char pad_00[0x88];
    Moby *bot;                              /* 0x88 */
} WeaponPickupState;

#define JUMP_BOOTS_FORM 0xEA6400D2

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;
extern const MATRIX3 g_identityMatrix3;
extern const VEC4 G_UpVector;

extern void WeaponPickup_DrawEffect__FP4Moby(Moby *self);
extern void WeaponPickup_CleanupDelivery__FP4Moby(Moby *self);
extern void WeaponPickup_CleanupForcedDelivery__FP4Moby(Moby *self);
extern void GadgetBotRappel_SetPickup__FP4MobyT0(Moby *bot, Moby *pickup);
extern void PLAYER_SetUserCam__Fb(int on);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void CONTROLLER_SetButtonsPressed__FUiUi(unsigned int pad, unsigned int buttons);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern int GU_IsOnFloor__FPC4VEC3fPfbii(const VEC3 *pos, float height, float *floor, int a, int b, int c);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *pos, float height, float *floor, int snap);
extern void VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX3 *in);
extern void VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f(VEC4 *out, const VEC4 *vector, const VEC4 *other, float angle);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void OverrideListener(const MATRIX4 *matrix)
{
    g_update_listener_override = 1;
    g_update_listener_overrideMat = *matrix;
}

static __inline__ int IsJumpBoots(const Moby *self)
{
    return self->type->forms[self->form].id == JUMP_BOOTS_FORM;
}

static __inline__ unsigned char IsAnimDone(const Moby *bot)
{
    return MOBY_CheckMobyAnimDone__FPC4Mobyb(bot, 1) != 0;
}

static __inline__ Bool IsHandOverDone(const Moby *bot)
{
    Bool done;

    done.value = 0;
    if (bot->mode == 3 && bot->phase == 3)
        done.value = IsAnimDone(bot);
    return done;
}

static __inline__ unsigned char IsOnFloor(const Moby *moby)
{
    return GU_IsOnFloor__FPC4VEC3fPfbii(&moby->pos, 0.2f, 0, 1, 0x38, 0);
}

/* Drops a position to the floor below it, if there is one near enough. */
static __inline__ void DropToFloor(VEC3 *position)
{
    VEC3 pos = *position;

    pos.y += -3.4f;
    if (GU_ClampToFloor__FP4VEC3fPfb(&pos, 3.6f, 0, 1))
        position->y = pos.y;
}

static __inline__ void SubtractScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x -= v->x * scale;
    out->y -= v->y * scale;
    out->z -= v->z * scale;
}

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

/* Points the model along a direction with a given up axis. */
static __inline__ void Orient(Moby *self, const VEC3 *up, const VEC3 *look)
{
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&self->right, &self->forward, up, look);
    Vec3Copy(&self->up, up);
}

void WeaponPickup_UpdateShowDelivery__FP4Moby(Moby *self)
{
    WeaponPickupState *state = self->state;
    unsigned int pressed;

    WeaponPickup_DrawEffect__FP4Moby(self);
    PLAYER_SetUserCam__Fb(1);
    OverrideListener(GetCameraMatrix());
    pressed = CONTROLLER_GetButtonsPressed__FUi(0x1000);
    if (GLOBAL_GetFlagBit__FUiUc(0xC6, 0) && (pressed & 0x400)) {
        VEC_CopyMat3Mat4__FP7MATRIX4PC7MATRIX3((MATRIX4 *)self, &g_identityMatrix3);
        DropToFloor(&self->pos);
        CONTROLLER_SetButtonsPressed__FUiUi(0x1000, pressed & ~0x400);
        WeaponPickup_CleanupDelivery__FP4Moby(self);
        self->mode = 2;
        return;
    }
    switch (state->bot->mode) {
    case 0:
    case 2:
        if (IsOnFloor(state->bot)) {
            state->bot->mode = 3;
            state->bot->phase = 0;
        }
        break;
    case 3: {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(state->bot);

        if (IsJumpBoots(self) && time < 2.0f / 25.0f) {
            GadgetBotRappel_SetPickup__FP4MobyT0(state->bot, 0);
            state->bot->mode = 6;
            state->bot->phase = 0;
        }
        if (IsHandOverDone(state->bot).value) {
            GadgetBotRappel_SetPickup__FP4MobyT0(state->bot, 0);
            state->bot->mode = 6;
            state->bot->phase = 0;
        }
        break;
    }
    case 6: {
        int isBoots = IsJumpBoots(self);
        float angle = 0.1f;

        if (isBoots)
            angle = 0.075f;
        VEC_RotateVecTowardsVec__FP4VEC4PC4VEC4T1f((VEC4 *)&self->up, (const VEC4 *)&self->up, &G_UpVector, angle);
        Orient(self, &self->up, &state->bot->forward);
        if (isBoots && !GU_ClampToFloor__FP4VEC3fPfb(&self->pos, 0.2f, 0, 1))
            self->pos.y -= 0.03f;
        if (MOBY_GetMobyAnimTime__FPC4Moby(state->bot) > 6.0f * (1.0f / 25.0f)) {
            SubtractScaled(&state->bot->pos, &state->bot->forward, 0.03f);
            if (MOBY_GetMobyAnimTime__FPC4Moby(state->bot) > 10.0f * (1.0f / 25.0f)) {
                self->timer = 0.0f;
                state->bot->mode = 1;
                state->bot->phase = 0;
            }
        }
        break;
    }
    case 1:
        self->timer += 1.0f / 25.0f;
        if (self->timer >= 1.5f) {
            if (self->phase == 0)
                WeaponPickup_CleanupDelivery__FP4Moby(self);
            else
                WeaponPickup_CleanupForcedDelivery__FP4Moby(self);
            self->mode = 2;
            GLOBAL_SetFlagBit__FUiUcUc(0xC6, 1, 0);
        }
        break;
    }
}
