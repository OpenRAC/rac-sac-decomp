/* MineCar_Update__FP4Mobyf -- 2464 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the mine car with the speed of the player's gadgetbot wheel, turning it
 * towards the next path point or letting it follow the path, and carries the bots that
 * stand on it. Also drives the camera, the bump sounds and the two widgets.
 */

typedef struct {
    float x;
    float y;
} VEC2;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[3];
} MATRIX3;

typedef struct {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;      /* 0x00 */
    void *type;          /* 0x40 */
    unsigned char form;  /* 0x44 */
    unsigned char mode;  /* 0x45 */
    char pad_46[0xE];
    void *params;        /* 0x54 */
    void *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;  /* 0x64 */
    unsigned int unk_68; /* 0x68 */
} Moby;

typedef struct {
    VEC3 pos;
    float *stop; /* 0x0C */
} PathPoint;

typedef struct {
    int unk_00;
    PathPoint *points;    /* 0x04 */
    char pad_08[0xC];
    unsigned short count; /* 0x14 */
} Path;

typedef struct {
    Moby *wheel;         /* 0x00 */
    Moby *frontWidget;   /* 0x04 */
    Moby *backWidget;    /* 0x08 */
    Path *path;          /* 0x0C */
    Moby *attachment[2]; /* 0x10 */
} MineCarParams;

typedef struct {
    char pad_00[0x18];
    unsigned int point;       /* 0x18 */
    float distance;           /* 0x1C */
    float turnAngle;          /* 0x20 */
    float turnSpeed;          /* 0x24 */
    int flags;                /* 0x28 */
    char pad_2C[8];
    float blockedTime;        /* 0x34 */
    unsigned int moveSound;   /* 0x38 */
    unsigned int bumpSound;   /* 0x3C */
} MineCarState;

typedef struct {
    float accel;
    float decel;
    float maxSpeed;
} SpringParams;

extern int G_invalidSoundHandle;
extern SpringParams D_L20_0023EBF8;
extern float D_L20_00206D68;

extern int GadgetBot_IsPlayerInWheel__Fv(void);
extern Moby *GadgetBot_GetPlayer__Fv(void);
extern int GadgetBot_GetWheelSpeed__FP4MobyPf(Moby *bot, float *speed);
extern void GadgetBotWheel_GetDir__FP4MobyP4VEC3(Moby *wheel, VEC3 *dir);
extern void GadgetBot_ForceStopWheel__Fv(void);
extern unsigned int GadgetBot_FindBotsOnMoby__FP4MobyPP4MobyUiff(Moby *self, Moby **bots, unsigned int max, float height, float radius);
extern int GadgetBotWidgetShared_IsActive__FP4Moby(Moby *widget);
extern void MineCar_SetWidgetPositions__FP4Moby(Moby *self);
extern void MineCar_FollowPath__FP4Mobyf(Moby *self, float speed);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern int SOUND_IsDone__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop_flag);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(VEC3 *dir, int camera, float time, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int camera, float time, int blend);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMSHAKE_VelocityImpulse__FPC4VEC3(VEC3 *v);
extern unsigned int CONTROLLER_GetButtonsPressedRightNow__FUi(unsigned int port);
extern void *CONTROLLER_GetData__FUi(unsigned int port);
extern unsigned int CONTROLLER_GetWorldLx__FPC14ControllerData(void *data);
extern unsigned int CONTROLLER_GetWorldLy__FPC14ControllerData(void *data);
extern float PLAYER_IN_NormalizeJoyVals__Fl(long value);
extern void VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *in);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void VEC_ConstructRotYMat3__FP7MATRIX3f(MATRIX3 *matrix, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *in, const MATRIX3 *rotation);
extern float sqrtf(float x);
extern float acosf(float x);
extern void GU_AccelDescel__FPffT0fff(float *value, float target, float *speed, float accel, float decel, float maxSpeed);
extern int GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(const VEC4 *dir, const VEC2 *point);
extern VEC3 *GAMETARGET_GetTargetPos__Fv(void);
extern void MOBY_Moved__FP4Moby(Moby *moby);

typedef struct {
    unsigned char value;
} Bool;

static __inline__ Bool IsZero(float v)
{
    Bool result;

    result.value = __builtin_fabsf(v) <= 0.00001f;
    return result;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float s)
{
    float dx = b->x * s;
    float dy = b->y * s;
    float dz = b->z * s;
    float x = a->x + dx;
    float y = a->y + dy;
    float z = a->z + dz;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Offset(VEC3 *v, const VEC3 *dir, float s)
{
    v->x += dir->x * s;
    v->y += dir->y * s;
    v->z += dir->z * s;
}

static __inline__ VEC3 *Scale(VEC3 *out, const VEC3 *a, float s)
{
    out->x = a->x * s;
    out->y = a->y * s;
    out->z = a->z * s;
    return out;
}

static __inline__ void ShakeCamera(const VEC3 *dir, float strength)
{
    VEC3 impulse;

    CAMSHAKE_VelocityImpulse__FPC4VEC3(Scale(&impulse, dir, strength));
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Flatten(VEC2 *out, const VEC4 *a)
{
    out->x = a->x;
    out->y = a->z;
}

static __inline__ void SubtractFlat(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ float DotFlat(const VEC2 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->z;
}

static __inline__ void SetLength(VEC2 *out, const VEC2 *in, float length)
{
    float scale = in->x * in->x + in->y * in->y;

    if (scale < 0.00000095367431640625f) {
        *out = *in;
    } else {
        scale = length / sqrtf(scale);
        out->x = scale * in->x;
        out->y = scale * in->y;
    }
}

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : *hi < *v ? hi : v;
}

static __inline__ int HasFlag(const MineCarState *state, int flag)
{
    return state->flags & flag;
}

static __inline__ void StopSound(unsigned int *handle)
{
    if (SOUND_IsHandleValid__FUi(*handle)) {
        SOUND_StopPositionalSound__FUib(*handle, 0);
        *handle = G_invalidSoundHandle;
    }
}

void MineCar_Update__FP4Mobyf(Moby *self, float dt)
{
    MineCarState *state = self->state;
    MineCarParams *params = self->params;

    state->flags = 0;
    if (self->mode == 0) {
        if (GadgetBot_IsPlayerInWheel__Fv() == (int)params->wheel) {
            self->mode = 1;
        }
        StopSound(&state->moveSound);
        MineCar_SetWidgetPositions__FP4Moby(self);
    } else {
        if (self->mode == 1) {
            float speed = 0.0f;
            VEC3 dir;

            if (!GadgetBot_GetWheelSpeed__FP4MobyPf(GadgetBot_GetPlayer__Fv(), &speed)) {
                self->mode = 0;
                return;
            }
            GadgetBotWheel_GetDir__FP4MobyP4VEC3(params->wheel, &dir);
            if (speed <= 0.25f) {
                AddScaled(&dir, &dir, (VEC3 *)&self->matrix.right, -0.25f);
            }
            CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(&dir, 10000, 0.1f, 0);
            {
                Path *path = params->path;

                if (GadgetBotWidgetShared_IsActive__FP4Moby(params->frontWidget) && GadgetBotWidgetShared_IsActive__FP4Moby(params->backWidget)) {
                    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(3.3f, 10000, 1.0f, 0);
                    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(10.17f, 10000, 1.0f, 0);
                    if (speed < 0.0f) {
                        if (state->point == 0 && IsZero(state->distance).value && DistanceSquared((VEC3 *)&self->matrix.pos, &path->points[0].pos) < 36.0f) {
                            state->flags |= 2;
                        }
                    } else if (speed > 0.0f) {
                        if (state->point + 1 < path->count) {
                            PathPoint *next = &path->points[state->point + 1];

                            if (next->stop != 0 && IsZero(*next->stop).value && DistanceSquared((VEC3 *)&self->matrix.pos, &next->pos) < 36.0f) {
                                state->flags |= 1;
                            }
                        }
                    }
                } else {
                    state->blockedTime -= 1.0f / 25.0f;
                    state->flags |= 1;
                    if (state->blockedTime <= 0.0f) {
                        unsigned int buttons = CONTROLLER_GetButtonsPressedRightNow__FUi(2);
                        float x = PLAYER_IN_NormalizeJoyVals__Fl(CONTROLLER_GetWorldLx__FPC14ControllerData(CONTROLLER_GetData__FUi(2)));
                        float y = PLAYER_IN_NormalizeJoyVals__Fl(CONTROLLER_GetWorldLy__FPC14ControllerData(CONTROLLER_GetData__FUi(2)));

                        if (x >= 0.1f || y >= 0.1f || (buttons & 0xC)) {
                            SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x15CA6DF8, 0xBC95199B, &self->matrix.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                            state->blockedTime = 0.5f;
                        }
                    }
                }
            }
            if (HasFlag(state, 1) || HasFlag(state, 2)) {
                if (__builtin_fabsf(speed) >= 0.5f) {
                    if (!SOUND_IsHandleValid__FUi(state->bumpSound) || SOUND_IsDone__FUi(state->bumpSound)) {
                        state->bumpSound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0xA7543F04, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
                    }
                    ShakeCamera((VEC3 *)&self->matrix.forward, 500.0f);
                }
                GadgetBot_ForceStopWheel__Fv();
                speed = 0.0f;
            } else {
                speed *= 5.0f * (1.0f / 25.0f);
            }
            {
                Moby *bots[3];
                MATRIX4 offsets[3];
                MATRIX4 inverse;
                unsigned int count;

                VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&inverse, &self->matrix);
                count = GadgetBot_FindBotsOnMoby__FP4MobyPP4MobyUiff(self, bots, 3, 0.3f, 0.1f);
                {
                    unsigned int i;

                    for (i = 0; i < count; i++) {
                        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&offsets[i], &bots[i]->matrix, &inverse);
                    }
                }
                if (IsZero(speed).value) {
                    VEC2 heading;
                    MATRIX3 rotation;
                    float dot;
                    float angle;
                    float limit;

                    StopSound(&state->moveSound);
                    if (state->point + 1 >= params->path->count) {
                        Flatten(&heading, &self->matrix.forward);
                    } else {
                        SubtractFlat(&heading, &params->path->points[state->point + 1].pos, &params->path->points[state->point].pos);
                        SetLength(&heading, &heading, 1.0f);
                    }
                    {
                        float lo = -1.0f;
                        float hi = 1.0f;

                        dot = DotFlat(&heading, &self->matrix.forward);
                        dot = *Clamp(&dot, &lo, &hi);
                    }
                    GU_AccelDescel__FPffT0fff(&state->turnAngle, (1.0f - dot) * 0.5f, &state->turnSpeed, D_L20_0023EBF8.accel, D_L20_0023EBF8.decel, D_L20_0023EBF8.maxSpeed);
                    angle = state->turnAngle;
                    limit = acosf(dot);
                    if (limit < angle) {
                        angle = limit;
                    }
                    if (!GU_IsPointToLeft__H2Z4VEC4Z4VEC2_PCX01PCX11_b(&self->matrix.forward, &heading)) {
                        angle = -angle;
                    }
                    VEC_ConstructRotYMat3__FP7MATRIX3f(&rotation, angle);
                    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, &rotation);
                } else {
                    MineCar_FollowPath__FP4Mobyf(self, speed);
                }
                {
                    unsigned int i;

                    for (i = 0; i < count; i++) {
                        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&bots[i]->matrix, &offsets[i], &self->matrix);
                        MOBY_Moved__FP4Moby(bots[i]);
                    }
                }
            }
            MineCar_SetWidgetPositions__FP4Moby(self);
        }
    }

    if (D_L20_00206D68 > 0.0f && (params->frontWidget->mode != 0 || params->backWidget->mode != 0)) {
        VEC3 eye;
        VEC3 toTarget;

        Copy(&eye, (VEC3 *)&params->wheel->matrix.pos);
        Offset(&eye, (VEC3 *)&params->wheel->matrix.right, -3.0f);
        Subtract(&toTarget, GAMETARGET_GetTargetPos__Fv(), &eye);
        CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(&toTarget, 20000, 0.5f, 0);
        D_L20_00206D68 -= 1.0f / 25.0f;
    }
    {
        Moby *attachment = params->attachment[0];
        Moby *wheel = params->wheel;

        attachment->flags |= 0x40;
        attachment->unk_68 = wheel->unk_68;
        attachment = params->attachment[1];
        attachment->flags |= 0x40;
        attachment->unk_68 = wheel->unk_68;
    }
}
