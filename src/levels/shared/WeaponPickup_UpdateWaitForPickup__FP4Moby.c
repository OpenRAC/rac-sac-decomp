/* WeaponPickup_UpdateWaitForPickup__FP4Moby -- 812 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits for the player to come near the weapon, then starts the pickup: fades
 * the music, places the player, plays the pickup animation and sets the camera.
 * A weapon the player already owns is removed.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

struct MATRIX3;
struct MATRIX4;
struct State;

typedef struct StateMachine {
    unsigned short flags;     /* 0x0 */
    unsigned short nextFlags; /* 0x2 */
} StateMachine;

struct Moby;
typedef void (*MobyAnimCallback)(struct Moby *moby);

typedef struct MobySub {
    char pad_00[0xB0];
    MobyAnimCallback postAnim; /* 0xB0 */
} MobySub;

typedef struct PickupParams {
    char pad_00[4];
    float field_04; /* 0x04 */
    float field_08; /* 0x08 */
    float field_0C; /* 0x0C */
    float field_10; /* 0x10 */
    float field_14; /* 0x14 */
} PickupParams;

typedef struct PickupState {
    char pad_00[0x34];
    float height;                   /* 0x34 */
    char pad_38[0x48];
    MobyAnimCallback savedPostAnim; /* 0x80 */
    unsigned char weapon;           /* 0x84 */
} PickupState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;             /* 0x30 */
    char pad_3C[9];
    unsigned char mode;   /* 0x45 */
    char pad_46[2];
    MobySub *sub;         /* 0x48 */
    char pad_4C[8];
    PickupParams *params; /* 0x54 */
    PickupState *state;   /* 0x58 */
    char pad_5C[8];
    unsigned int flags;   /* 0x64 */
} Moby;

typedef struct GadgetState {
    char pad_00[0x44];
    int field_44; /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;              /* 0x30 */
    char pad_03C[0x224];
    Moby *moby;            /* 0x260 */
    char pad_264[0x158];
    int anim;              /* 0x3BC */
    char pad_3C0[0x1B4];
    GadgetState *gadgets;  /* 0x574 */
    char pad_578[0x53C];
    StateMachine states;   /* 0xAB4 */
    char pad_AB8[0x200];
    char pickupState[0x538]; /* 0xCB8 */
    int field_11F0;          /* 0x11F0 */
} PLAYER;

typedef struct WeaponPickupInfo {
    unsigned int gadget; /* 0x00 */
    int field_04;
    float radiusSquared; /* 0x08 */
    char pad_0C[0x10];
} WeaponPickupInfo;

typedef struct { PLAYER *player; } ActivePlayer;

extern ActivePlayer g_pActivePlayer;
extern int G_levelId;
extern WeaponPickupInfo D_L01_002AE628[];
extern const struct MATRIX3 D_L01_003B0EB8;
extern struct MATRIX4 D_L01_003B2A10;
extern Moby *D_L01_0026CB8C;

extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void WeaponPickup_DrawEffect__FP4Moby(Moby *moby);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(
    struct MATRIX4 *output, const struct MATRIX4 *input, const struct MATRIX3 *rotation);
extern void LevelMusic_Fade__FUib(unsigned int channel, int stop);
extern void WeaponPickup_GiveWeapon__FP4Moby(Moby *moby);
extern void WEAPON_ShowWeapon__FP6PLAYERb(PLAYER *player, int show);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const void *matrix);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);
extern void CAMDRIVER_MakeMatrix__FP7MATRIX4PC4VEC3fffff(
    struct MATRIX4 *matrix, const VEC3 *target, float a, float b, float c, float d, float e);
extern struct MATRIX4 *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(
    float *pos, float *target, int system, void *data);
extern void CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
    int system, struct MATRIX4 *(*update)(float *, float *, int, void *), void *data);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void PLAYER_SetUserCam__Fb(int on);
extern void WeaponPickup_PlayerPostAnimCallback__FP4Moby(Moby *moby);

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

void WeaponPickup_UpdateWaitForPickup__FP4Moby(Moby *self)
{
    PickupState *state = self->state;
    PickupParams *params = self->params;
    WeaponPickupInfo *info = &D_L01_002AE628[state->weapon];
    PLAYER *player;

    if (GADGET_PlayerHasGadget__FUi(info->gadget)) {
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        return;
    }

    WeaponPickup_DrawEffect__FP4Moby(self);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(
        (struct MATRIX4 *)self, (struct MATRIX4 *)self, &D_L01_003B0EB8);

    player = g_pActivePlayer.player;
    if (DistanceSquared(&self->pos, &player->pos) < info->radiusSquared) {
        if (D_L01_0026CB8C != 0) {
            return;
        }
        D_L01_0026CB8C = self;
        LevelMusic_Fade__FUib(0, 0);

        if (info->gadget == 0x20) {
            self->mode = 4;
            self->flags |= 0x20;
            WeaponPickup_GiveWeapon__FP4Moby(self);
            return;
        }

        WEAPON_ShowWeapon__FP6PLAYERb(player, 0);
        PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer.player, state);
        self->pos.y = state->height + 0.3f;

        if (player->gadgets->field_44 == 1) {
            player->anim = 0x9A;
            MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 0x9A, 0.0f);
            SetActiveState__12StateMachineP5State(&player->states, (struct State *)player->pickupState);
            player->field_11F0 &= ~2;
        } else if (g_pActivePlayer.player->gadgets->field_44 == 0) {
            player->states.nextFlags = player->states.flags = 0x40;
            player->anim = 0x51;
            MOBY_SnapMobyAnim__FP4MobyUif(player->moby, 0x51, 0.0f);
        }

        MOBY_SetEnemyCanUpdate__Fb(0);
        if (G_levelId == 1) {
            VEC3 spot;

            spot.x = -35.1f;
            spot.y = 1.75f;
            spot.z = -59.0f;
            if (DistanceSquared(&spot, &g_pActivePlayer.player->pos) < 900.0f) {
                params->field_14 = 90.0f;
            }
        }

        CAMDRIVER_MakeMatrix__FP7MATRIX4PC4VEC3fffff(
            &D_L01_003B2A10, &self->pos, params->field_14, params->field_10,
            params->field_04, params->field_08, params->field_0C);
        CAMERA_PushSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
            0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &D_L01_003B2A10);
        CONTROLLER_SetActiveContext__FUi(0x1000);
        PLAYER_SetUserCam__Fb(1);

        self->mode = 3;
        state->savedPostAnim = player->moby->sub->postAnim;
        player->moby->sub->postAnim = WeaponPickup_PlayerPostAnimCallback__FP4Moby;
    }
}
