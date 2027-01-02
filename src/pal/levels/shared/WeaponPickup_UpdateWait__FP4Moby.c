/* WeaponPickup_UpdateWait__FP4Moby -- 1120 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Keeps a pickup turning until the player steps into its trigger, announces the
 * delivery, then after a moment creates the gadget bot that brings the weapon
 * and blends to the camera that shows it. A pickup the player already owns is
 * destroyed. As in the retail code, the choice of a random help text tests its
 * range for zero although the range is always 2 or 3.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MATRIX3 MATRIX3;
typedef struct Trigger Trigger;
typedef struct BlendToCameraContext BlendToCameraContext;

typedef struct WeaponPickupParams {
    int unk_00;
    float cameraArgs[3];       /* 0x04 */
    float cameraPitch;         /* 0x10 */
    float cameraYaw;           /* 0x14 */
    Trigger *trigger;          /* 0x18 */
} WeaponPickupParams;

typedef struct WeaponPickupState {
    MATRIX4 matrix;            /* 0x00 */
    char pad_40[0x44];
    unsigned char weapon;      /* 0x84 */
    char pad_85[3];
    struct Moby *deliveryBot;  /* 0x88 */
} WeaponPickupState;

typedef struct Moby {
    MATRIX4 matrix;            /* 0x00 */
    char pad_40[5];
    unsigned char mode;        /* 0x45 */
    unsigned char phase;       /* 0x46 */
    char pad_47[0x0D];
    WeaponPickupParams *params; /* 0x54 */
    WeaponPickupState *state;  /* 0x58 */
    char pad_5C[8];
    int flags;                 /* 0x64 */
    char pad_68[8];
    float timer;               /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                  /* 0x30 */
} PLAYER;

typedef struct PickupWeapon {
    int gadget;                /* 0x00 */
    char pad_04[0x18];
} PickupWeapon;

typedef MATRIX4 *(*CameraUpdate)(float *a, float *b, int system, void *data);

extern const PickupWeapon D_L01_002AE628[19];
extern MATRIX3 D_L01_003B0EB8;
extern Moby *D_L01_0026CB8C;
extern PLAYER *g_pActivePlayer;
extern const char D_L01_002AA198[];
extern const char D_L01_002AA1B8[];
extern const char D_L01_002AA1D8[];
extern const VEC3 G_UpVector;
extern int G_levelId;
extern MATRIX4 D_L01_003B2A10;
extern BlendToCameraContext D_L01_003B0E48;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;

extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *out, const MATRIX4 *m, const MATRIX3 *rotation);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC4 *point);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int rand(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void GadgetBotRappel_SetPickup__FP4MobyT0(Moby *bot, Moby *pickup);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern void CAMDRIVER_MakeMatrix__FP7MATRIX4PC4VEC3fffff(MATRIX4 *out, const VEC4 *target, float a, float b, float c, float d, float e);
extern MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int system, void *data);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
    int system, CameraUpdate update, void *data, const MATRIX4 *from, float rate, BlendToCameraContext *context);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void PLAYER_SetUserCam__Fb(int on);

#define SHOW_HELP(text, id, now)                                    \
    do {                                                            \
        HUDHELP_ForgetHelpWasShown__Fi(id);                         \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, now, 0); \
    } while (0)

static __inline__ int RandomBelow(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ int RandomInt(int lo, int hi)
{
    return lo + RandomBelow(hi - lo);
}

static __inline__ void Copy(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

void WeaponPickup_UpdateWait__FP4Moby(Moby *moby)
{
    WeaponPickupState *state = moby->state;
    WeaponPickupParams *params = moby->params;
    const PickupWeapon *weapon = &D_L01_002AE628[state->weapon];

    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&moby->matrix, &moby->matrix, &D_L01_003B0EB8);
    if (GADGET_PlayerHasGadget__FUi(weapon->gadget)) {
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        return;
    }
    moby->timer += 1.0f / 25.0f;
    if (moby->phase == 0) {
        if (D_L01_0026CB8C == 0 && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->pos)) {
            if (!GLOBAL_GetFlagBit__FUiUc(0xC6, 0)) {
                SHOW_HELP(D_L01_002AA198, -0x1D3, 1);
            } else {
                switch (RandomInt(weapon->gadget == 0x20, 3)) {
                case 0:
                    SHOW_HELP(D_L01_002AA198, -0x1D3, 0);
                    break;
                case 1:
                    SHOW_HELP(D_L01_002AA1B8, -0x1D4, 0);
                    break;
                case 2:
                default:
                    SHOW_HELP(D_L01_002AA1D8, -0x1D5, 0);
                    break;
                }
            }
            D_L01_0026CB8C = moby;
            moby->phase = 1;
        }
    } else if (moby->timer >= 1.5f) {
        MATRIX4 matrix;
        Moby *bot;
        const MATRIX4 *from;

        moby->timer = 0.0f;
        Copy(&matrix.row[3], (const VEC3 *)&moby->matrix.row[3]);
        Copy(&matrix.row[1], &G_UpVector);
        Negate(&matrix.row[2], &state->matrix.row[2]);
        Negate(&matrix.row[0], &state->matrix.row[0]);
        matrix.row[0].w = 0.0f;
        matrix.row[1].w = 0.0f;
        matrix.row[2].w = 0.0f;
        matrix.row[3].w = 1.0f;
        bot = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0xD2F32E52, 0xD2F32E52, &matrix, 7);
        state->deliveryBot = bot;
        if (bot == 0) {
            moby->mode = 2;
            moby->flags &= ~0x20;
            return;
        }
        bot->matrix.row[3].y += 2.0f;
        GadgetBotRappel_SetPickup__FP4MobyT0(state->deliveryBot, moby);
        moby->flags &= ~0x20;
        MOBY_SetEnemyCanUpdate__Fb(0);
        if (G_levelId == 1) {
            VEC3 spot;

            spot.x = -35.1f;
            spot.y = 1.75f;
            spot.z = -59.0f;
            if (DistanceSquared(&spot, &g_pActivePlayer->pos) < 900.0f) {
                params->cameraYaw = 90.0f;
            }
        }
        CAMDRIVER_MakeMatrix__FP7MATRIX4PC4VEC3fffff(&D_L01_003B2A10, &moby->matrix.row[3], params->cameraYaw, params->cameraPitch,
            params->cameraArgs[0], params->cameraArgs[1], params->cameraArgs[2]);
        from = g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
        CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &D_L01_003B2A10,
            from, -1.0f / (0.5f * 25.0f), &D_L01_003B0E48);
        CONTROLLER_SetActiveContext__FUi(0x1000);
        PLAYER_SetUserCam__Fb(1);
        moby->phase = 0;
        moby->mode = 1;
    }
}
