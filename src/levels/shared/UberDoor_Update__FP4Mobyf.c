/* UberDoor_Update__FP4Mobyf -- 1764 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the door's state machine: waits for something to activate it, slides it
 * between its closed and open positions, plays the end-of-travel sound and tints
 * the door by its lock state.
 */

typedef struct VEC3 {
    float x;                        /* 0x0 */
    float y;                        /* 0x4 */
    float z;                        /* 0x8 */
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    int asset;                      /* 0x0 */
    int unk_04;                     /* 0x4 */
} SOUND_ASSET_HANDLE;

typedef struct UberDoorParams {
    char pad_00[4];
    float speed;                    /* 0x04 */
    char pad_08[0x18];
    void *trigger;                  /* 0x20 */
    char pad_24[9];
    unsigned char startsOpen;       /* 0x2D */
    unsigned char drawDistance;     /* 0x2E */
    unsigned char mobiesHold;       /* 0x2F */
    char pad_30[3];
    unsigned char showLock;         /* 0x33 */
} UberDoorParams;

typedef struct UberDoorState {
    char pad_00[0xC];
    VEC3 closedPos;                 /* 0x0C */
    char pad_18[0x14];
    SOUND_ASSET_HANDLE stopSound;   /* 0x2C */
    unsigned char locked;           /* 0x34 */
    unsigned char toggled;          /* 0x35 */
} UberDoorState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    UberDoorParams *params;         /* 0x54 */
    UberDoorState *state;           /* 0x58 */
    char pad_5C[0x10];
    unsigned int color;             /* 0x6C */
    float openAmount;               /* 0x70 */
    char pad_74[2];
    unsigned char drawDistance;     /* 0x76 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern int UberDoor_CheckLock__FP4Moby(Moby *moby);
extern int UberDoor_CheckUnlock__FP4Moby(Moby *moby);
extern int UberDoor_CheckActivate__FP4Moby(Moby *moby);
extern int UberDoor_CheckMobiesActivate__FP4Moby(Moby *moby);
extern int UberDoor_CheckPlayerActivate__FP4Moby(Moby *moby);
extern int UberDoor_IsLocked__FP4Moby(Moby *moby);
extern void UberDoor_GetOpenPos__FP4MobyP4VEC3(Moby *moby, VEC3 *pos);
extern void UberDoor_Moved__FP4Moby(Moby *moby);
extern void func_L01_112BF8(Moby *moby, int mode);
extern int SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(SOUND_ASSET_HANDLE *handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
                                                                 const SOUND_ASSET_HANDLE *handle,
                                                                 float volume, float pitch, int b,
                                                                 float dist, unsigned char c, int d);

static __inline__ float SmoothStep(const float *a, const float *b, float t)
{
    float t2;

    if (t <= 0.0001f)
        return *a;
    if (t >= 0.999f)
        return *b;
    t2 = t * t;
    return (*b - *a) * (t2 * -2.0f * t + t2 * 3.0f) + *a;
}

static __inline__ void SmoothStepVec3(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = SmoothStep(&a->x, &b->x, t);
    out->y = SmoothStep(&a->y, &b->y, t);
    out->z = SmoothStep(&a->z, &b->z, t);
}

static __inline__ int IsNearZero(float x)
{
    return __builtin_fabsf(x) <= 0.00001f;
}

static __inline__ int ShouldClose(const UberDoorParams *params,
                                  const UberDoorState *state, int active)
{
    if (!params->startsOpen) {
        if (active)
            return 1;
    } else {
        if (!active)
            return 1;
    }
    return state->toggled != 0;
}

void UberDoor_Update__FP4Mobyf(Moby *moby, float dt)
{
    UberDoorParams *params = moby->params;
    UberDoorState *state = moby->state;
    VEC3 openPos;
    unsigned char arrived;

    if (params->trigger != 0
        && !TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->pos))
        return;

    UberDoor_CheckLock__FP4Moby(moby);
    UberDoor_CheckUnlock__FP4Moby(moby);

    switch (moby->mode) {
    case 1:
        if (!UberDoor_CheckUnlock__FP4Moby(moby)) {
            state->locked = 1;
            state->toggled = 1;
        }
        /* fall through */
    case 0:
        if (params->startsOpen)
            func_L01_112BF8(moby, 5);
        else
            func_L01_112BF8(moby, 3);
        moby->drawDistance = params->drawDistance;
        break;

    case 2:
        moby->openAmount += params->speed;
        if (moby->openAmount > 1.0f)
            moby->openAmount = 1.0f;
        UberDoor_GetOpenPos__FP4MobyP4VEC3(moby, &openPos);
        SmoothStepVec3(&moby->pos, &state->closedPos, &openPos, moby->openAmount);
        UberDoor_Moved__FP4Moby(moby);
        arrived = IsNearZero(moby->openAmount - 1.0f);
        if (arrived) {
            const SOUND_ASSET_HANDLE *sound = &state->stopSound;
            SOUND_ASSET_HANDLE handle = *sound;

            if (SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(&handle))
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, sound, 1.0f, 1.0f, 1,
                                                                      1.0f, 0, 0);
            func_L01_112BF8(moby, 3);
        }
        break;

    case 3: {
        int active = UberDoor_CheckActivate__FP4Moby(moby);
        int close;

        if (params->mobiesHold && UberDoor_CheckMobiesActivate__FP4Moby(moby))
            break;
        close = ShouldClose(params, state, active);
        if (close)
            func_L01_112BF8(moby, 4);
        break;
    }

    case 4:
        moby->openAmount -= params->speed;
        if (moby->openAmount < 0.0f)
            moby->openAmount = 0.0f;
        if (!UberDoor_CheckLock__FP4Moby(moby) && UberDoor_CheckActivate__FP4Moby(moby))
            func_L01_112BF8(moby, 2);
        UberDoor_GetOpenPos__FP4MobyP4VEC3(moby, &openPos);
        SmoothStepVec3(&moby->pos, &state->closedPos, &openPos, moby->openAmount);
        UberDoor_Moved__FP4Moby(moby);
        arrived = IsNearZero(moby->openAmount);
        if (arrived) {
            const SOUND_ASSET_HANDLE *sound = &state->stopSound;
            SOUND_ASSET_HANDLE handle = *sound;

            if (SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(&handle))
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, sound, 1.0f, 1.0f, 1,
                                                                      1.0f, 0, 0);
            func_L01_112BF8(moby, 5);
        }
        break;

    case 5: {
        int open = 0;
        int mobies;
        int near;

        state->toggled = 0;
        mobies = UberDoor_CheckMobiesActivate__FP4Moby(moby);
        if (params->mobiesHold && mobies) {
            open = 1;
            if (state->locked)
                state->toggled = 1;
        } else if (state->locked) {
            break;
        }
        near = mobies || UberDoor_CheckPlayerActivate__FP4Moby(moby);
        if (params->startsOpen) {
            if (near)
                open = 1;
        } else {
            if (!near)
                open = 1;
        }
        if (open)
            func_L01_112BF8(moby, 2);
        break;
    }
    }

    if (params->showLock)
        moby->color = UberDoor_IsLocked__FP4Moby(moby) ? 0xFF3310DF : 0xFF33DF10;
}
