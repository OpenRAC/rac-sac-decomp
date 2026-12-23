/* DamStampede_Begin__FP4Moby -- 556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the stampede ride: takes over the camera, puts the object back at its
 * start, resets the hazards and gives the player the number of hits allowed.
 */

typedef struct VEC3 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                                /* 0x00 */
    float y;                                /* 0x04 */
    float z;                                /* 0x08 */
    float w;                                /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                            /* 0x00 */
} MATRIX4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x05];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0x29];
    float timer;                            /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x274];
    float health;                           /* 0x274 */
} PLAYER;

typedef struct ActivePlayer {
    PLAYER *player;
} ActivePlayer;

extern Moby *D_L27_0020BB18;
extern const VEC3 D_L27_00242B40;
extern const VEC3 D_L27_00242B30;
extern const VEC3 G_LeftVector;
extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;
extern ActivePlayer g_pActivePlayer;
extern unsigned int g_tweak_gcp_stunned_hits_replay;
extern unsigned int g_tweak_gcp_stunned_hits;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern unsigned char g_update_listener_override;
extern MATRIX4 g_update_listener_overrideMat;

extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC3 *position);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void DamLawnmower_ForceStop__Fv(void);
extern void DamSponge_KillAnyAttacks__Fv(void);
extern void DamCow_ResetHitCount__Fv(void);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void GCP_EnableHealthRegen__Fb(int enable);

static __inline__ void Copy(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC4 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void OverrideListener(const MATRIX4 *mat)
{
    g_update_listener_override = 1;
    g_update_listener_overrideMat = *mat;
}

void DamStampede_Begin__FP4Moby(Moby *self)
{
    PLAYER *player;

    D_L27_0020BB18 = self;
    self->mode = 0;
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
    Copy(&self->pos, &D_L27_00242B40);
    Negate(&self->up, &G_LeftVector);
    Copy(&self->right, &G_AtVector);
    Copy(&self->forward, &G_UpVector);
    PLAYER_SetPosition__FPC4VEC3(&D_L27_00242B30);
    CONTROLLER_SetActiveContext__FUi(0);
    DamLawnmower_ForceStop__Fv();
    DamSponge_KillAnyAttacks__Fv();
    DamCow_ResetHitCount__Fv();
    self->phase = 0;
    self->timer = 0.0f;
    player = g_pActivePlayer.player;
    if (GLOBALVARS_IsInReplayMode__Fv()) {
        player->health = g_tweak_gcp_stunned_hits_replay;
    } else {
        player->health = g_tweak_gcp_stunned_hits;
    }
    GCP_EnableHealthRegen__Fb(0);
    OverrideListener(GetCameraMatrix());
}
