/* WeaponPickup_CleanupDelivery__FP4Moby -- 164 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Destroys the delivered weapon moby, blends back to the game camera and gives
 * control back to the player and the enemies.
 */

struct Moby;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef MATRIX4 *(*CameraUpdateFn)(float *, float *, int camera, void *data);

typedef struct WeaponPickupState {
    char pad_00[0x80];
    void (*savedPostAnim)(struct Moby *moby);   /* 0x80 */
    char pad_84[0x88 - 0x84];
    struct Moby *weapon;        /* 0x88 */
} WeaponPickupState;

typedef struct AnimData {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);        /* 0xB0 */
} AnimData;

typedef struct Moby {
    char pad_00[0x48];
    AnimData *anim;             /* 0x48 */
    char pad_4C[0x58 - 0x4C];
    WeaponPickupState *state;   /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    int unk_70;                 /* 0x70 */
} Moby;

extern unsigned int D_L01_0026CB8C;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern char D_L01_003B0E48[];
extern unsigned char g_update_listener_override;
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern MATRIX4 *CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(float *, float *, int camera, void *data);
extern void CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(int camera, CameraUpdateFn update, void *data, const MATRIX4 *from, float time, void *context);
extern void MOBY_SetEnemyCanUpdate__Fb(int enable);

void WeaponPickup_CleanupDelivery__FP4Moby(Moby *moby)
{
    WeaponPickupState *state = moby->state;
    const MATRIX4 *from;

    moby->unk_70 = 0;
    if (state->weapon != 0) {
        MOBY_DestroyMoby__FP4MobybN21(state->weapon, 1, 1, 1);
        state->weapon = 0;
    }
    CONTROLLER_SetActiveContext__FUi(2);
    from = g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
    CAMERA_BlendToCamera__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4PvPC7MATRIX4fP20BlendToCameraContext(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0, from, -1.0f / (0.5f * 25.0f), D_L01_003B0E48);
    g_update_listener_override = 0;
    MOBY_SetEnemyCanUpdate__Fb(1);
    D_L01_0026CB8C = 0;
}
