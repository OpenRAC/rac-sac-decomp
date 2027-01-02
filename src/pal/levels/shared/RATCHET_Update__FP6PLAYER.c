/* RATCHET_Update__FP6PLAYER -- 18052 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the player as Ratchet for one frame: runs the state he is in, which moves
 * him, plays his animations and picks the state that follows, then does the work that
 * is common to most states. Two calls have a result that nothing reads: the ammunition
 * count in state 55 and the animation time in state 12. States 49 and 55 restore the
 * forward spring in both arms of a test, and states 69 and 75 test the same result for
 * being set and then for being 2. Some stores are overwritten before anything uses them:
 * turning to the camera copies the height of its direction and then clears it, and clears
 * the fourth component twice; states 18 and 35 also copy a height and then clear it; and
 * the value that state 63 sets on its first run is always replaced. State 31 makes the
 * same call in both arms of a test, with the weapon object or with none, and state 41 can
 * count its timer down twice in one frame.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct SPRING_V4 {
    VEC4 value;                             /* 0x00 */
    VEC4 target;                            /* 0x10 */
    VEC4 velocity;                          /* 0x20 */
    float gain;                             /* 0x30 */
    float field_34;                         /* 0x34 */
    float field_38;                         /* 0x38 */
} SPRING_V4;

typedef struct EasedValue {
    float value;                            /* 0x00 */
    float target;                           /* 0x04 */
    float speed;                            /* 0x08 */
    float acceleration;                     /* 0x0C */
    float deceleration;                     /* 0x10 */
    float maxSpeed;                         /* 0x14 */
} EasedValue;

typedef struct Controls {
    VEC4 direction;                         /* 0x00 */
    float magnitude;                        /* 0x10 */
    unsigned int held;                      /* 0x14 */
    unsigned int pressed;                   /* 0x18 */
    float stickX;                           /* 0x1C */
    float stickY;                           /* 0x20 */
} Controls;

typedef struct ANIM_Mixer {
    char pad_00[0x10];
    float rate;                             /* 0x10 */
} ANIM_Mixer;

typedef struct Moby {
    VEC4 row[4];                            /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[2];
    ANIM_Mixer *mixer;                      /* 0x48 */
    char pad_4C[0x18];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
} Moby;

typedef struct PLR_FLAGS {
    unsigned int running : 1;
    unsigned int flags_1 : 4;
    unsigned int canFire : 1;
    unsigned int falling : 1;
    unsigned int flag_7 : 1;
    unsigned char wading : 1;
    unsigned int flags_9 : 11;
    unsigned int strafing : 1;
    unsigned char flag_21 : 1;
    unsigned int flags_22 : 2;
    unsigned char nextSwing : 1;
    unsigned int flags_25 : 3;
    unsigned int flag_28 : 1;
    unsigned int flags_29 : 3;
} PLR_FLAGS;

typedef struct PLAYER {
    VEC4 row[3] __attribute__((aligned(16))); /* 0x000 */
    VEC3 pos;                               /* 0x030 */
    char pad_03C[0x44];
    Controls controls;                      /* 0x080 */
    char pad_0A4[8];
    VEC3 velocity;                          /* 0x0AC */
    char pad_0B8[4];
    SPRING_V4 moveSpring;                   /* 0x0BC */
    SPRING_V4 forwardSpring;                /* 0x0F8 */
    EasedValue speed;                       /* 0x134 */
    float field_14C;                        /* 0x14C */
    float field_150;                        /* 0x150 */
    float field_154;                        /* 0x154 */
    char pad_158[0xC];
    float controlStrength;                  /* 0x164 */
    float field_168;                        /* 0x168 */
    float field_16C;                        /* 0x16C */
    char pad_170[0x48];
    float field_1B8;                        /* 0x1B8 */
    char pad_1BC[0x18];
    EasedValue height;                      /* 0x1D4 */
    char pad_1EC[0x10];
    VEC3 up;                                /* 0x1FC */
    char pad_208[0x24];
    Moby *ground;                           /* 0x22C */
    char pad_230[4];
    float groundHeight;                     /* 0x234 */
    char pad_238[0x28];
    Moby *moby;                             /* 0x260 */
    PLR_FLAGS flags;                        /* 0x264 */
    char pad_268[8];
    unsigned char fireAgain : 1;             /* 0x270 */
    unsigned int flags_270 : 31;
    float field_274;                        /* 0x274 */
    char pad_278[4];
    VEC3 hitDirection;                      /* 0x27C */
    char pad_288[0x2C];
    float idleTimer;                        /* 0x2B4 */
    int idleAnim;                           /* 0x2B8 */
    char pad_2BC[8];
    float fallDistance;                     /* 0x2C4 */
    char pad_2C8[0x7C];
    int weapon;                             /* 0x344 */
    char pad_348[0x18];
    int field_360;                          /* 0x360 */
    char pad_364[0xD];
    unsigned char field_371;                /* 0x371 */
    unsigned char field_372;                /* 0x372 */
    unsigned char field_373;                /* 0x373 */
    char pad_374[0x40];
    Moby *weaponMoby;                       /* 0x3B4 */
    char pad_3B8[4];
    int anim;                               /* 0x3BC */
    char pad_3C0[0x6F4];
    short state;                            /* 0xAB4 */
    short nextState;                        /* 0xAB6 */
    char pad_AB8[2];
    unsigned short floatPhase;              /* 0xABA */
    char pad_ABC[0x10];
    float gravity;                          /* 0xACC */
    float glideGravity;                     /* 0xAD0 */
    char pad_AD4[8];
    float glideDelay;                       /* 0xADC */
    char pad_AE0[4];
    float gravityMod;                       /* 0xAE4 */
    char pad_AE8[4];
    float field_AEC;                        /* 0xAEC */
    float landTimer;                        /* 0xAF0 */
    VEC3 jumpDirection;                     /* 0xAF4 */
    float jumpSpeed;                        /* 0xB00 */
    char pad_B04[4];
    int jumpPhase;                          /* 0xB08 */
    float jumpTime;                         /* 0xB0C */
    float jumpLength;                       /* 0xB10 */
    VEC4 wallNormal;                        /* 0xB14 */
    VEC4 wallEnd;                           /* 0xB24 */
    VEC4 wallStart;                         /* 0xB34 */
    char pad_B44[0x50];
    Moby *helipack;                         /* 0xB94 */
    char pad_B98[4];
    float deathTimer;                       /* 0xB9C */
    char pad_BA0[0x20];
    VEC4 restartForward;                    /* 0xBC0 */
} PLAYER;

typedef struct PLAYER_GROUND_MOVES {
    int anim;                               /* 0x00 */
    float speed;                            /* 0x04 */
    char pad_08[0x14];
} PLAYER_GROUND_MOVES;

typedef struct CollSurfaceInfo {
    char pad_00[0x14];
    int kind;                               /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

typedef struct GlobalVars {
    char pad_00[0x40];
    unsigned short field_40;                /* 0x40 */
    unsigned short field_42;                /* 0x42 */
} GlobalVars;

typedef struct GadgetData {
    char pad_00[0x60];
    int ammo;                               /* 0x60 */
} GadgetData;

typedef struct Tunable { float value; } Tunable;

typedef struct GameMode { int mode; int args[2]; } GameMode;

extern GlobalVars *pGV;
extern unsigned char g_cam_HasBeenUpdated;
extern VEC4 g_cam_worldMat[4];
extern VEC3 G_ZeroVector;
extern const VEC3 G_UpVector;
extern const float g_plr_coll_sphr_y_ofs;
extern const float g_plr_coll_sphr_rad;
extern const float g_plr_coll_sphr_jump_rad_mod;
extern float g_plr_line_coll_y_ofs;
extern float g_ratchet_float_y_vel_max;
extern float g_ratchet_float_max_roll_ang;
extern PLAYER_GROUND_MOVES g_ratchet_gnd_move_spds[];
extern PLAYER_GROUND_MOVES g_ratchet_gnd_move_spds_water[];
extern PLAYER_GROUND_MOVES g_ratchet_gnd_move_spds_strafeBack[];
extern void *g_outOfAmmoSound;
extern float D_L03_00295F74;
extern float D_L03_00296054;
extern float D_L03_00296064;
extern float D_L03_00296068;
extern float D_L03_0029606C;
extern Tunable D_L03_00296070;
extern float D_L03_00296074;
extern float D_L03_00296078;
extern Tunable D_L03_0029607C;
extern float D_L03_00296080;
extern float D_L03_00296084;
extern Tunable D_L03_00296088;
extern float D_L03_003D5AA0;
extern int D_L03_003D5AA4;

extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);
extern float acosf(float x);
extern float tanf(float x);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *value, float target, float *speed, float acceleration, float deceleration, float maxSpeed);
extern void GU_CopySpring_V4__FP9SPRING_V4T0b(SPRING_V4 *dst, SPRING_V4 *src, int copyAll);
extern int GU_Fall__FP4VEC3fT0fii(VEC3 *pos, float radius, VEC3 *velocity, float gravity, int flags, int mask);
extern int GU_IsPointToLeft__H2Z4VEC4Z4VEC4_PCX01PCX11_b(const VEC4 *a, const VEC4 *b);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(Moby *moby, void *sound, void *p, int a, int b, int c, int d, int e);
extern int ANIM_IsBlending__FPC10ANIM_Mixer(ANIM_Mixer *mixer);
extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(VEC3 *out, CollSurfaceInfo *info, const VEC3 *center, float radius, int flags, int a, int b, unsigned int c, int d);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(float *distance, CollSurfaceInfo *info, const VEC3 *origin, const VEC3 *dir, float length, int flags, int a, int b, unsigned int c);
extern int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(const PLAYER *player);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int GADGET_CanRunOutOfAmmo__FUi(unsigned int gadget);
extern int Hypershot_GetTarget__FP4Moby(Moby *moby);
extern int Wrench_StartWrenchThrow__FP4Moby(Moby *moby);
extern void WrenchShared_PlaySwingSound__FP4Moby(Moby *moby);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int camera, float time, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int camera, float time, int blend);
extern void CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(const VEC3 *dir, int camera, float time, int blend);
extern void CAMDRIVER_RestoreDistance__Fif16CamPropertyBlend(int camera, float time, int blend);
extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *callback, void *arg);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern GameMode UPDATE_GetGameMode__Fv(void);
extern void UPDATE_SetGameMode__F14GAME_MODE_LISTUi(int mode, unsigned int arg);
extern int PAUSEMODE_IsPauselessMode__Fv(void);
extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int mode);
extern void PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(PLAYER *player);
extern void PLAYER_GainDampControlDirStr__FP6PLAYER(PLAYER *player);
extern void PLAYER_UpdateOrientation__FP6PLAYER(PLAYER *player);
extern void PLAYER_UpdateMovement__FP6PLAYER(PLAYER *player);
extern void PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(PLAYER *player, VEC4 *dir, float speed);
extern float PLAYER_SlerpForwardGainDamp__FP6PLAYER(PLAYER *player);
extern int PLAYER_distToGround__FPfP4VEC4f(float *distance, VEC4 *pos, float height);
extern int PLAYER_FindAppropriateGroundAnim__FP6PLAYERPC19PLAYER_GROUND_MOVESffi(PLAYER *player, const PLAYER_GROUND_MOVES *moves, float runSpeed, float walkSpeed, int count);
extern int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(PLAYER *player, float *height, float up, float down, float *angle, int *status, VEC3 *normal);
extern void FIRSTPERSON_GetPlayerCollisionBounds__FP6PLAYERPfT1(PLAYER *player, float *offset, float *radius);
extern void FIRSTPERSON_ExitState__FP6PLAYERb(PLAYER *player, int immediate);
extern void FIRSTPERSON_Update__FP6PLAYERP7MATRIX4(PLAYER *player, void *matrix);
extern int FIRSTPERSON_CheckExitState__FP6PLAYER(PLAYER *player);
extern int FIRSTPERSON_CanFireGun__FP6PLAYER(PLAYER *player);
extern void RATCHET_PreUpdate__FP7RATCHET(PLAYER *self);
extern void RATCHET_PreState__FP7RATCHET(PLAYER *self);
extern void RATCHET_defaultUpdate__FP7RATCHET(PLAYER *self);
extern void RATCHET_ChangeStates__FP7RATCHET(PLAYER *self);
extern void RATCHET_SetOnGround__FP7RATCHETb(PLAYER *self, int updateWade);
extern void RATCHET_SetInWaterState__FP7RATCHET(PLAYER *self);
extern void RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(PLAYER *self);
extern void RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(PLAYER *self, int a, int b);
extern void RATCHET_UpdateControlsCrouch_ActionButtons__FP7RATCHET(PLAYER *self);
extern void RATCHET_UpdateControlsAIR_ActionButtons__FP7RATCHETb(PLAYER *self, int a);
extern void RATCHET_UpdateWade__FP7RATCHETPC19PLAYER_GROUND_MOVES(PLAYER *self, const PLAYER_GROUND_MOVES *moves);
extern int RATCHET_JumpFallCheckLanding__FP7RATCHET(PLAYER *self);
extern void RATCHET_JumpApplyGrav__FP7RATCHETf(PLAYER *self, float gravity);
extern void RATCHET_JumpSetPhase__FP7RATCHET(PLAYER *self);
extern void RATCHET_JumpDecreaseGravity__FP7RATCHET(PLAYER *self);
extern int RATCHET_JumpCheckForGlide__FP7RATCHET(PLAYER *self);
extern void RATCHET_RestoreGravityModToZero__FP7RATCHET(PLAYER *self);
extern int RATCHET_CheckSwitchToHookshot__FP7RATCHET(PLAYER *self);
extern int RATCHET_CheckWallKick__FP7RATCHET(PLAYER *self);
extern int RATCHET_CheckDoubleJump__FP7RATCHET(PLAYER *self);
extern int RATCHET_CheckJumpAttack__FP7RATCHET(PLAYER *self);
extern int RATCHET_CheckJumpBuffer__FP7RATCHET(PLAYER *self);
extern int RATCHET_isHeroNFramesFromGround__FP7RATCHET(PLAYER *self);
extern void RATCHET_CollisionSphere__FP7RATCHETfffii(PLAYER *self, float offset, float radius, float extraRadius, int flags, int mask);
extern void RATCHET_UpdateDeathCamera__FP6PLAYER(PLAYER *player);
extern void RATCHET_UpdateGetHitFlatten__FP7RATCHET(PLAYER *self);
extern void BOLTCRANK_Update__FP7RATCHET(PLAYER *self);
extern void LEDGEGRAB_Update__FP7RATCHET(PLAYER *self);
extern void ZIPLINE_Update__FP7RATCHET(PLAYER *self);
extern void GRINDRAIL_Update__FP7RATCHET(PLAYER *self);
extern void SLIDE_Update__FP7RATCHET(PLAYER *self);
extern void SWIM_Update__FP7RATCHET(PLAYER *self);
extern void MAGNABOOTS_Update__FP7RATCHET(PLAYER *self);
extern void HOOKSHOT_Update__FP7RATCHET(PLAYER *self);

#define EASE(e) \
    GU_AccelDescelFrameCorrect__FPffT0fff(&(e).value, (e).target, &(e).speed, (e).acceleration, (e).deceleration, (e).maxSpeed)

/* Heads for the given speed half again as fast as usual. */
#define BRAKE_TO(self, goal) \
    (self)->speed.target = goal; \
    GU_AccelDescelFrameCorrect__FPffT0fff(&(self)->speed.value, (self)->speed.target, &(self)->speed.speed, \
        (self)->speed.acceleration * 1.5f, (self)->speed.deceleration, (self)->speed.maxSpeed)

/* Stick pulled back, or the matching button when the second control scheme is on. */
#define IS_BACKING(self) \
    (pGV->field_40 != 0 ? ((self)->controls.held & 8) != 0 : (self)->controls.stickY < 0.0f)

#define FIRE_BUTTON(buttons) \
    (((buttons) & 0x40) || (pGV->field_42 != 0 && ((buttons) & 0x200)))

#define PLAY_ANIM(self, id, blend) \
    (self)->anim = id; \
    MOBY_BlendMobyAnim__FP4MobyUifbT3f((self)->moby, id, blend, 0, 1, 0.0f)

static __inline__ VEC4 *CameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? g_cam_worldMat : 0;
}

static __inline__ int IsStrafing(const PLR_FLAGS *flags)
{
    return flags->strafing;
}

static __inline__ int HasWeapon(const PLAYER *self, int weapon)
{
    return self->weapon == weapon;
}

static __inline__ int IsInPhase(const PLAYER *self, int phase)
{
    return self->jumpPhase == phase;
}

static __inline__ void StartFalling(PLAYER *self, float value)
{
    if (!IsInPhase(self, 2)) {
        self->field_AEC = value;
    }
    self->jumpPhase = 2;
}

static __inline__ void LimitFall(float *speed, float limit)
{
    if (*speed < limit) {
        *speed = limit;
    }
}

static __inline__ int IsTrue(unsigned char value)
{
    return value;
}

static __inline__ int IsHeld(const Controls *controls, unsigned int button)
{
    return controls->held & button;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

static __inline__ void SetDirection(VEC4 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = 0.0f;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static __inline__ void CopyXZ(VEC4 *out, const VEC3 *a)
{
    out->x = a->x;
    out->z = a->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SetSphere(VEC4 *out, const VEC3 *pos, float radius, float lift)
{
    out->x = pos->x;
    out->y = pos->y + lift;
    out->z = pos->z;
    out->w = radius;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float DotXZ(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lenSq < 9.5367431640625e-07f)) {
        float inv = 1.0f / sqrtf(lenSq);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static __inline__ void NormalizeTo(VEC3 *out, const VEC3 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lenSq < 9.5367431640625e-07f)) {
        float inv = 1.0f / sqrtf(lenSq);

        out->x = inv * v->x;
        out->y = inv * v->y;
        out->z = inv * v->z;
    }
}

static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *other)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lenSq < 9.5367431640625e-07f) {
        Copy(out, other);
    } else {
        float inv = 1.0f / sqrtf(lenSq);

        out->x = inv * v->x;
        out->y = inv * v->y;
        out->z = inv * v->z;
    }
}

static __inline__ void NormalizeFast(VEC3 *out, const VEC3 *v)
{
    float inv = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);

    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
}

static __inline__ void SetLength(VEC3 *out, const VEC3 *v, float length, const VEC3 *other)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lenSq < 9.5367431640625e-07f) {
        Copy(out, other);
    } else {
        float scale = length / sqrtf(lenSq);

        out->x = scale * v->x;
        out->y = scale * v->y;
        out->z = scale * v->z;
    }
}

/* Turns the player to where the camera looks, along the ground. */
static __inline__ void FaceCamera(PLAYER *self, SPRING_V4 *forward)
{
    SetDirection(&forward->target, (const VEC3 *)&CameraMatrix()[2]);
    forward->target.y = 0.0f;
    Normalize((VEC3 *)&forward->target);
    forward->target.w = 0.0f;
    self->controlStrength = 1.0f;
    PLAYER_SlerpForwardGainDamp__FP6PLAYER(self);
}

static __inline__ void FollowStick(PLAYER *self, const Controls *controls)
{
    if (controls != 0) {
        float strength = controls->magnitude;
        VEC4 dir = controls->direction;

        if (strength != 0.0f) {
            Copy4(&self->forwardSpring.target, &dir);
        }
        self->controlStrength = strength;
    }
}

static __inline__ void AimCameraAlong(const VEC4 *forward)
{
    VEC3 dir;

    Copy(&dir, (const VEC3 *)forward);
    dir.y = 0.0f;
    CAMDRIVER_SetAzimuthFacingDirection__FPC4VEC3if16CamPropertyBlend(&dir, 100, 1.0f, 3);
}

static __inline__ int IsPauselessGame(void)
{
    return IsTrue(UPDATE_GetGameMode__Fv().mode == 6 && PAUSEMODE_IsPauselessMode__Fv());
}

static __inline__ float Random(void)
{
    return (float)rand() * 4.6566128730773926e-10f;
}

static __inline__ float RandomRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * Random();
}

static __inline__ float Smooth(const float *from, const float *to, float t)
{
    if (t <= 0.0001f) {
        return *from;
    }
    if (t >= 0.999f) {
        return *to;
    }
    {
        float t2 = t * t;

        return (*to - *from) * (t2 * -2.0f * t + t2 * 3.0f) + *from;
    }
}

static __inline__ void SmoothVec(VEC3 *out, const VEC3 *from, const VEC3 *to, float t)
{
    out->x = Smooth(&from->x, &to->x, t);
    out->y = Smooth(&from->y, &to->y, t);
    out->z = Smooth(&from->z, &to->z, t);
}

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : *hi < *v ? hi : v;
}

void RATCHET_Update__FP6PLAYER(PLAYER *self)
{
    Controls *controls = &self->controls;
    VEC3 *pos;

    RATCHET_PreUpdate__FP7RATCHET(self);
    RATCHET_PreState__FP7RATCHET(self);

    switch (self->state) {
    case 0: {
        float strength = controls->magnitude;
        float blend;
        int reset;

        if (self->controls.held & 0x300) {
            self->flags.strafing = 0;
        }
        RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(self, 1, 0);
        if (self->ground != 0) {
            float y = self->ground->row[3].y;
            float change = y - self->groundHeight;

            self->groundHeight = y;
            self->height.target += change;
        }
        EASE(self->height);
        self->pos.y = self->height.value;
        if (strength > 0.0f) {
            if (IS_BACKING(self) && self->weapon != 1) {
                self->field_1B8 = 0.0f;
                self->nextState = 45;
            } else {
                self->nextState = 2;
            }
        }
        blend = 0.125f;
        reset = 0;
        if (self->idleTimer <= 0.0f) {
            self->idleTimer = RandomRange(300.0f * (1.0f / 25.0f), 720.0f * (1.0f / 25.0f));
            self->anim = self->idleAnim;
            if (self->idleAnim == 74) {
                self->idleAnim = 75;
            } else {
                self->idleAnim = 74;
            }
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, self->anim, 0.2f, 0, 1, 0.0f);
        } else if (self->anim == 74 || self->anim == 75) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
                blend = 0.5f;
                reset = 1;
            }
        } else {
            reset = self->anim != 0;
        }
        if (reset) {
            PLAY_ANIM(self, 0, blend);
        }
        if (IsStrafing(&self->flags)) {
            FaceCamera(self, &self->forwardSpring);
        }
        RATCHET_SetOnGround__FP7RATCHETb(self, 0);
        break;
    }
    case 65:
        if (self->weapon == 6) {
            self->forwardSpring.gain = 0.15f;
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            BRAKE_TO(self, 0.0f);
            PLAYER_UpdateMovement__FP6PLAYER(self);
            RATCHET_SetOnGround__FP7RATCHETb(self, 1);
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
                self->nextState = 66;
            }
        } else {
            self->nextState = 0;
        }
        break;
    case 66:
        if (self->weapon == 6) {
            PLAYER_UpdateMovement__FP6PLAYER(self);
            RATCHET_SetOnGround__FP7RATCHETb(self, 1);
        } else {
            self->nextState = 0;
        }
        break;
    case 67:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            if (self->speed.target >= 0.01f) {
                self->nextState = 2;
            } else {
                self->nextState = 0;
            }
        } else if (MOBY_GetMobyAnimTime__FPC4Moby(self->moby) >= 0.13333334f) {
            float strength = controls->magnitude;

            if (self->controls.held & 0x300) {
                self->flags.strafing = 0;
            }
            RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(self, 1, 1);
            if (self->ground != 0) {
                float y = self->ground->row[3].y;
                float change = y - self->groundHeight;

                self->groundHeight = y;
                self->height.target += change;
            }
            EASE(self->height);
            self->pos.y = self->height.value;
            if (strength > 0.0f) {
                if (IS_BACKING(self) && self->weapon != 1) {
                    self->field_1B8 = 0.0f;
                    self->nextState = 45;
                } else {
                    self->nextState = 2;
                }
            }
            if (IsStrafing(&self->flags)) {
                FaceCamera(self, &self->forwardSpring);
            }
            RATCHET_SetOnGround__FP7RATCHETb(self, 0);
        } else {
            self->forwardSpring.gain = 0.15f;
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            BRAKE_TO(self, 0.05f);
            PLAYER_UpdateMovement__FP6PLAYER(self);
            RATCHET_SetOnGround__FP7RATCHETb(self, 1);
        }
        break;
    case 21: {
        SPRING_V4 *forward = &self->forwardSpring;

        {
            SPRING_V4 saved;

            GU_CopySpring_V4__FP9SPRING_V4T0b(&saved, forward, 0);
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(self, 0, 0);
            if (controls->magnitude > 0.0f) {
                if (IS_BACKING(self) && self->weapon != 1) {
                    self->field_1B8 = 0.0f;
                    self->nextState = 45;
                    GU_CopySpring_V4__FP9SPRING_V4T0b(forward, &saved, 0);
                } else {
                    self->nextState = 2;
                }
            }
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
                self->nextState = 0;
                PLAY_ANIM(self, 0, 0.2f);
            }
            RATCHET_SetOnGround__FP7RATCHETb(self, 1);
        }
        break;
    }
    case 49:
    case 55: {
        SPRING_V4 *forward = &self->forwardSpring;

        {
            SPRING_V4 saved;

            GU_CopySpring_V4__FP9SPRING_V4T0b(&saved, forward, 0);
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(self, 0, 0);
            if (controls->magnitude > 0.0f) {
                if (IS_BACKING(self) && self->weapon != 1) {
                    self->field_1B8 = 0.0f;
                    self->nextState = 45;
                    GU_CopySpring_V4__FP9SPRING_V4T0b(forward, &saved, 0);
                } else {
                    self->nextState = 2;
                    GU_CopySpring_V4__FP9SPRING_V4T0b(forward, &saved, 0);
                }
            }
            if (self->state == 55) {
                if (self->weaponMoby == 0) {
                    break;
                }
                if (self->controls.held & 0x40) {
                    WEAPON_GetCurrWeapAmmo__FPC6PLAYER(self);
                }
            } else {
                if (!MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 0)) {
                    break;
                }
            }
            self->nextState = 0;
            PLAY_ANIM(self, 0, 0.2f);
        }
        break;
    }
    case 28: {
        SPRING_V4 *forward = &self->forwardSpring;

        {
            SPRING_V4 saved;

            GU_CopySpring_V4__FP9SPRING_V4T0b(&saved, forward, 0);
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(self, 0, 0);
            if (controls->magnitude > 0.0f) {
                if (IS_BACKING(self) && self->weapon != 1) {
                    self->field_1B8 = 0.0f;
                    self->nextState = 45;
                    GU_CopySpring_V4__FP9SPRING_V4T0b(forward, &saved, 0);
                } else {
                    self->nextState = 2;
                }
            }
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
                self->nextState = 0;
                PLAY_ANIM(self, 0, 0.2f);
            }
            RATCHET_SetOnGround__FP7RATCHETb(self, 1);
        }
        break;
    }
    case 61: {
        SPRING_V4 *forward = &self->forwardSpring;

        {
            SPRING_V4 saved;

            GU_CopySpring_V4__FP9SPRING_V4T0b(&saved, forward, 0);
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(self, 0, 0);
            if (controls->magnitude > 0.0f) {
                if (IS_BACKING(self) && self->weapon != 1) {
                    self->field_1B8 = 0.0f;
                    self->nextState = 45;
                    GU_CopySpring_V4__FP9SPRING_V4T0b(forward, &saved, 0);
                } else {
                    self->nextState = 2;
                }
            }
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
                self->nextState = 0;
                PLAY_ANIM(self, 89, 0.2f);
            }
            RATCHET_SetOnGround__FP7RATCHETb(self, 1);
        }
        break;
    }
    case 62:
        if (IsStrafing(&self->flags)) {
            PLAYER_SlerpForwardGainDamp__FP6PLAYER(self);
        }
        if (self->weaponMoby->mode != 11) {
            self->nextState = 0;
        }
        RATCHET_SetOnGround__FP7RATCHETb(self, 1);
        break;
    case 1: {
        float strength;

        {
            VEC4 dir;

            self->forwardSpring.gain = 0.3f;
            self->forwardSpring.field_34 = 0.2f;
            self->forwardSpring.field_38 = 0.05f;
            if (self->anim == 16 || self->anim == 17) {
                float t = MOBY_GetMobyAnimTime__FPC4Moby(self->moby);

                if (t < 0.16666667f || t > 0.3f) {
                    self->forwardSpring.gain = 0.0f;
                }
            }
            strength = controls->magnitude;
            dir = controls->direction;
            self->controlStrength = strength;
            if (strength != 0.0f && (fabsf(controls->stickX) > 0.5f || (controls->held & 3))) {
                Copy4(&self->forwardSpring.target, &dir);
                self->controlStrength = 1.0f;
            } else {
                self->controlStrength = 0.0f;
            }
            self->speed.target = 0.0f;
            PLAYER_GainDampControlDirStr__FP6PLAYER(self);
            RATCHET_UpdateControlsCrouch_ActionButtons__FP7RATCHET(self);
            PLAYER_UpdateMovement__FP6PLAYER(self);
            if (!(controls->held & 0x2000)) {
                self->nextState = 0;
            }
            RATCHET_SetOnGround__FP7RATCHETb(self, 0);
            if (self->field_16C > 0.0f) {
                if (self->anim != 17) {
                    PLAY_ANIM(self, 17, 0.125f);
                }
            } else if (self->field_16C < 0.0f) {
                if (self->anim != 16) {
                    PLAY_ANIM(self, 16, 0.125f);
                }
            } else {
                if (self->anim != 15) {
                    PLAY_ANIM(self, 15, 0.125f);
                }
            }
        }
        break;
    }
    case 45: {
        SPRING_V4 *forward;
        SPRING_V4 *move;
        float distance;
        int ground;

        {
            SPRING_V4 saved;
            VEC3 oldPos;

            RATCHET_SetOnGround__FP7RATCHETb(self, 1);
            forward = &self->forwardSpring;
            GU_CopySpring_V4__FP9SPRING_V4T0b(&saved, forward, 0);
            move = &self->moveSpring;
            GU_CopySpring_V4__FP9SPRING_V4T0b(forward, move, 0);
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(self, 0, 1);
            pos = &self->pos;
            Copy(&oldPos, pos);
            PLAYER_UpdateMovement__FP6PLAYER(self);
            ground = PLAYER_distToGround__FPfP4VEC4f(&distance, (VEC4 *)pos, 0.7f);
            if (ground == 1 || ground == 5) {
                Copy(pos, &oldPos);
                if (self->field_168 < 0.005f) {
                    self->field_168 = 0.005f;
                }
            }
            GU_CopySpring_V4__FP9SPRING_V4T0b(move, forward, 0);
            GU_CopySpring_V4__FP9SPRING_V4T0b(forward, &saved, 0);
            if (self->speed.target == 0.0f) {
                self->nextState = 0;
                PLAY_ANIM(self, 0, 0.125f);
            } else {
                const PLAYER_GROUND_MOVES *moves;
                int found;

                if (!IsStrafing(&self->flags)) {
                    self->nextState = 2;
                }
                moves = g_ratchet_gnd_move_spds_strafeBack;
                found = PLAYER_FindAppropriateGroundAnim__FP6PLAYERPC19PLAYER_GROUND_MOVESffi(self, moves, moves[1].speed, moves[0].speed, 1);
                if (self->flags.wading) {
                    if (found) {
                        RATCHET_UpdateWade__FP7RATCHETPC19PLAYER_GROUND_MOVES(self, &moves[1]);
                    }
                }
                if (!found) {
                    PLAY_ANIM(self, 0, 0.2f);
                    self->moby->mixer->rate = 1.0f;
                }
                FaceCamera(self, forward);
            }
        }
        break;
    }
    case 2: {
        float distance;
        int ground;

        {
            VEC3 oldPos;

            RATCHET_SetOnGround__FP7RATCHETb(self, 1);
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(self, 0, 1);
            pos = &self->pos;
            Copy(&oldPos, pos);
            PLAYER_UpdateMovement__FP6PLAYER(self);
            ground = PLAYER_distToGround__FPfP4VEC4f(&distance, (VEC4 *)pos, 0.7f);
            if (ground == 1 || ground == 5) {
                Copy(pos, &oldPos);
                if (self->field_168 < 0.005f) {
                    self->field_168 = 0.005f;
                }
            }
            if (self->speed.target == 0.0f) {
                self->nextState = 0;
                PLAY_ANIM(self, 0, 0.125f);
            } else {
                int found;

                if (self->flags.wading) {
                    const PLAYER_GROUND_MOVES *moves = g_ratchet_gnd_move_spds_water;

                    found = PLAYER_FindAppropriateGroundAnim__FP6PLAYERPC19PLAYER_GROUND_MOVESffi(self, moves, moves[1].speed, moves[0].speed, 1);
                    if (found) {
                        RATCHET_UpdateWade__FP7RATCHETPC19PLAYER_GROUND_MOVES(self, &moves[1]);
                    }
                } else {
                    const PLAYER_GROUND_MOVES *moves = g_ratchet_gnd_move_spds;

                    found = PLAYER_FindAppropriateGroundAnim__FP6PLAYERPC19PLAYER_GROUND_MOVESffi(self, moves, moves[2].speed, moves[0].speed, -1);
                }
                if (!found) {
                    PLAY_ANIM(self, 0, 0.2f);
                    self->moby->mixer->rate = 1.0f;
                }
                if (self->anim != 3) {
                    self->flags.running = 1;
                }
            }
        }
        break;
    }
    case 13:
        self->velocity.y = -0.02f;
        RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
        PLAYER_UpdateMovement__FP6PLAYER(self);
        if (!(controls->held & 0x80) && !(pGV->field_42 != 0 && (controls->held & 0x100))) {
            self->nextState = 4;
            self->field_AEC = 5.0f;
            RATCHET_JumpFallCheckLanding__FP7RATCHET(self);
        } else {
            RATCHET_CheckSwitchToHookshot__FP7RATCHET(self);
            RATCHET_UpdateControlsAIR_ActionButtons__FP7RATCHETb(self, 1);
            RATCHET_JumpFallCheckLanding__FP7RATCHET(self);
        }
        break;
    case 3:
    case 46: {
        SPRING_V4 *move;
        SPRING_V4 *forward;
        int useCamera;

        {
            SPRING_V4 saved;

            RATCHET_JumpApplyGrav__FP7RATCHETf(self, self->gravity + self->gravityMod);
            RATCHET_JumpSetPhase__FP7RATCHET(self);
            if (self->jumpPhase == 2) {
                self->flags.falling = 1;
            }
            if (RATCHET_CheckWallKick__FP7RATCHET(self)) {
                break;
            }
            if (RATCHET_CheckDoubleJump__FP7RATCHET(self)) {
                break;
            }
            RATCHET_CheckSwitchToHookshot__FP7RATCHET(self);
            if (RATCHET_CheckJumpAttack__FP7RATCHET(self)) {
                break;
            }
            if (self->state == 3 && self->glideDelay != 0.0f) {
                unsigned int held;

                self->glideDelay -= 1.0f;
                if (self->glideDelay <= 0.0f) {
                    self->glideDelay = 0.0f;
                }
                held = self->controls.held;
                if (self->nextState == -1 && (held & 0x2000) && self->helipack != 0) {
                    if (self->speed.value > 0.001f || IsHeld(&self->controls, 4) || self->controls.stickY > 0.0f) {
                        self->nextState = 12;
                    }
                }
            }
            RATCHET_JumpDecreaseGravity__FP7RATCHET(self);
            move = &self->moveSpring;
            forward = &self->forwardSpring;
            useCamera = 0;
            if (IsStrafing(&self->flags) && !HasWeapon(self, 1)) {
                if (self->state == 46 || Dot((const VEC3 *)&move->value, (const VEC3 *)&CameraMatrix()[2]) < 0.0f) {
                    useCamera = 1;
                }
            }
            if (useCamera) {
                GU_CopySpring_V4__FP9SPRING_V4T0b(&saved, forward, 0);
                GU_CopySpring_V4__FP9SPRING_V4T0b(forward, move, 0);
            } else {
                GU_CopySpring_V4__FP9SPRING_V4T0b(move, forward, 0);
            }
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            PLAYER_UpdateMovement__FP6PLAYER(self);
            if (self->field_1B8 == 1.0f) {
                Copy((VEC3 *)&forward->value, (const VEC3 *)&forward->target);
                Copy((VEC3 *)&forward->velocity, &G_ZeroVector);
            }
            if (useCamera) {
                GU_CopySpring_V4__FP9SPRING_V4T0b(move, forward, 0);
                GU_CopySpring_V4__FP9SPRING_V4T0b(forward, &saved, 0);
                if (self->state != 46) {
                    forward->gain = 0.05f;
                }
                FaceCamera(self, forward);
            }
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1) || self->velocity.y < 0.0f) {
                self->nextState = 4;
            }
        }
        break;
    }
    case 47:
        RATCHET_JumpApplyGrav__FP7RATCHETf(self, self->gravity);
        RATCHET_JumpSetPhase__FP7RATCHET(self);
        RATCHET_CheckSwitchToHookshot__FP7RATCHET(self);
        NormalizeTo((VEC3 *)&self->forwardSpring.target, &self->jumpDirection);
        self->forwardSpring.target.w = 0.0f;
        self->speed.target = self->jumpSpeed;
        EASE(self->speed);
        PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(self, &self->forwardSpring.target, self->speed.value);
        RATCHET_JumpFallCheckLanding__FP7RATCHET(self);
        self->controlStrength = 1.0f;
        PLAYER_SlerpForwardGainDamp__FP6PLAYER(self);
        if (self->fallDistance > 340.0f) {
            self->nextState = 39;
        }
        break;
    case 4:
    case 57: {
        SPRING_V4 *move;
        SPRING_V4 *forward;
        int useCamera;

        {
            SPRING_V4 saved;

            RATCHET_JumpApplyGrav__FP7RATCHETf(self, self->gravity + self->gravityMod);
            RATCHET_JumpSetPhase__FP7RATCHET(self);
            RATCHET_RestoreGravityModToZero__FP7RATCHET(self);
            if (RATCHET_CheckJumpBuffer__FP7RATCHET(self)) {
                break;
            }
            if (RATCHET_CheckWallKick__FP7RATCHET(self)) {
                break;
            }
            if (RATCHET_CheckDoubleJump__FP7RATCHET(self)) {
                break;
            }
            RATCHET_CheckSwitchToHookshot__FP7RATCHET(self);
            if (RATCHET_CheckJumpAttack__FP7RATCHET(self)) {
                break;
            }
            if (self->flags.flag_21 && RATCHET_JumpFallCheckLanding__FP7RATCHET(self)) {
                break;
            }
            RATCHET_JumpCheckForGlide__FP7RATCHET(self);
            RATCHET_UpdateControlsAIR_ActionButtons__FP7RATCHETb(self, 1);
            move = &self->moveSpring;
            forward = &self->forwardSpring;
            useCamera = 0;
            if (IsStrafing(&self->flags) && !HasWeapon(self, 1)) {
                if (self->state != 57 && Dot((const VEC3 *)&move->value, (const VEC3 *)&CameraMatrix()[2]) < 0.0f) {
                    useCamera = 1;
                }
            }
            if (useCamera) {
                GU_CopySpring_V4__FP9SPRING_V4T0b(&saved, forward, 0);
                GU_CopySpring_V4__FP9SPRING_V4T0b(forward, move, 0);
            } else {
                GU_CopySpring_V4__FP9SPRING_V4T0b(move, forward, 0);
            }
            if (self->state == 57) {
                FollowStick(self, &self->controls);
                PLAYER_SlerpForwardGainDamp__FP6PLAYER(self);
                EASE(self->speed);
            } else {
                RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            }
            PLAYER_UpdateMovement__FP6PLAYER(self);
            if (useCamera) {
                GU_CopySpring_V4__FP9SPRING_V4T0b(move, forward, 0);
                GU_CopySpring_V4__FP9SPRING_V4T0b(forward, &saved, 0);
                forward->gain = 0.05f;
                FaceCamera(self, forward);
            }
            RATCHET_JumpFallCheckLanding__FP7RATCHET(self);
            if (self->fallDistance > 340.0f) {
                self->nextState = 39;
            }
        }
        break;
    }
    case 5:
        BRAKE_TO(self, 0.0f);
        PLAYER_UpdateMovement__FP6PLAYER(self);
        self->landTimer -= 1.0f / 25.0f;
        if (self->landTimer <= 0.0f) {
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(self, 1, 0);
            if (self->speed.target > 0.01f && self->landTimer <= 0.0f) {
                self->nextState = 2;
            }
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextState = 0;
        }
        RATCHET_SetOnGround__FP7RATCHETb(self, 1);
        break;
    case 51: {
        float t = MOBY_GetMobyAnimTime__FPC4Moby(self->moby);

        if (t <= 0.2f) {
            SmoothVec(&self->pos, (const VEC3 *)&self->wallStart, (const VEC3 *)&self->wallEnd, t / 0.2f);
            Negate((VEC3 *)&self->forwardSpring.target, (const VEC3 *)&self->wallNormal);
            self->speed.target = 0.13f;
            {
                VEC4 sphere;
                VEC3 hit;
                CollSurfaceInfo info;
                float distance;

                SetSphere(&sphere, &self->pos, g_plr_coll_sphr_rad + g_plr_coll_sphr_jump_rad_mod, g_plr_coll_sphr_y_ofs);
                distance = MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(&hit, &info, (const VEC3 *)&sphere,
                    sphere.w, 0x68, 0, 0, 0, 1);
                if (fabsf(distance - sphere.w) > 0.0001f) {
                    VEC3 away;

                    Subtract(&away, (const VEC3 *)&sphere, &hit);
                    SetLength(&away, &away, sphere.w, &G_ZeroVector);
                    sphere.x = hit.x + away.x;
                    sphere.y = hit.y + away.y;
                    sphere.z = hit.z + away.z;
                    self->wallEnd.x += sphere.x - self->pos.x;
                    self->wallEnd.z += sphere.z - self->pos.z;
                    if (info.kind == 2) {
                        self->wallEnd.y += sphere.y - (self->pos.y + g_plr_coll_sphr_y_ofs);
                    }
                }
            }
        } else {
            RATCHET_JumpApplyGrav__FP7RATCHETf(self, self->gravity + self->gravityMod);
            RATCHET_JumpSetPhase__FP7RATCHET(self);
            Copy4(&self->forwardSpring.target, &self->wallNormal);
            self->speed.target = 0.13f;
            EASE(self->speed);
            PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(self, &self->wallNormal, self->speed.value);
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
                self->nextState = 4;
                self->field_AEC = 0.0f;
                self->gravityMod = 0.0f;
            }
        }
        self->speed.acceleration = 0.05f;
        self->controlStrength = 1.0f;
        PLAYER_SlerpForwardGainDamp__FP6PLAYER(self);
        EASE(self->speed);
        break;
    }
    case 6: {
        SPRING_V4 *move;
        SPRING_V4 *forward;
        int useCamera;

        {
            SPRING_V4 saved;

            RATCHET_JumpApplyGrav__FP7RATCHETf(self, self->gravity + self->gravityMod);
            RATCHET_JumpSetPhase__FP7RATCHET(self);
            move = &self->moveSpring;
            forward = &self->forwardSpring;
            useCamera = 0;
            if (IsStrafing(&self->flags) && !HasWeapon(self, 1)) {
                if (Dot((const VEC3 *)&move->value, (const VEC3 *)&CameraMatrix()[2]) < 0.0f) {
                    useCamera = 1;
                }
            }
            if (useCamera) {
                GU_CopySpring_V4__FP9SPRING_V4T0b(&saved, forward, 0);
                GU_CopySpring_V4__FP9SPRING_V4T0b(forward, move, 0);
            } else {
                GU_CopySpring_V4__FP9SPRING_V4T0b(move, forward, 0);
            }
            RATCHET_CheckSwitchToHookshot__FP7RATCHET(self);
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            PLAYER_UpdateMovement__FP6PLAYER(self);
            if (useCamera) {
                GU_CopySpring_V4__FP9SPRING_V4T0b(move, forward, 0);
                GU_CopySpring_V4__FP9SPRING_V4T0b(forward, &saved, 0);
                SetDirection(&forward->target, (const VEC3 *)&CameraMatrix()[2]);
                forward->gain = 0.05f;
                forward->target.y = 0.0f;
                Normalize((VEC3 *)&forward->target);
                forward->target.w = 0.0f;
                self->controlStrength = 1.0f;
                PLAYER_SlerpForwardGainDamp__FP6PLAYER(self);
            }
            RATCHET_JumpFallCheckLanding__FP7RATCHET(self);
            RATCHET_JumpCheckForGlide__FP7RATCHET(self);
            if (!RATCHET_CheckJumpAttack__FP7RATCHET(self) && self->nextState == -1) {
                if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
                    self->nextState = 4;
                    self->field_AEC = 0.0f;
                    self->gravityMod = 0.0f;
                }
            } else {
                self->gravityMod = 0.0f;
            }
        }
        break;
    }
    case 14:
        BRAKE_TO(self, 0.0f);
        RATCHET_JumpApplyGrav__FP7RATCHETf(self, self->gravity);
        RATCHET_JumpSetPhase__FP7RATCHET(self);
        RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
        PLAYER_UpdateMovement__FP6PLAYER(self);
        if (MOBY_GetMobyAnimTime__FPC4Moby(self->moby) > 0.23333333f) {
            self->nextState = 15;
            self->moby->mixer->rate = 0.1f;
        }
        break;
    case 15: {
        int near;

        BRAKE_TO(self, 0.0f);
        RATCHET_JumpApplyGrav__FP7RATCHETf(self, self->gravity);
        RATCHET_JumpSetPhase__FP7RATCHET(self);
        RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
        PLAYER_UpdateMovement__FP6PLAYER(self);
        near = RATCHET_isHeroNFramesFromGround__FP7RATCHET(self);
        if (near != 0) {
            if (near == 2) {
                RATCHET_SetInWaterState__FP7RATCHET(self);
            } else {
                self->nextState = 16;
                self->moby->mixer->rate = 1.0f;
            }
        }
        RATCHET_JumpFallCheckLanding__FP7RATCHET(self);
        break;
    }
    case 16:
        BRAKE_TO(self, 0.0f);
        RATCHET_JumpApplyGrav__FP7RATCHETf(self, self->gravity);
        RATCHET_JumpSetPhase__FP7RATCHET(self);
        RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
        PLAYER_UpdateMovement__FP6PLAYER(self);
        RATCHET_JumpFallCheckLanding__FP7RATCHET(self);
        if (self->fallDistance > 340.0f) {
            self->nextState = 39;
        }
        if (self->nextState == 5) {
            self->nextState = 17;
        }
        break;
    case 17:
        BRAKE_TO(self, 0.0f);
        self->landTimer -= 1.0f / 25.0f;
        if (self->landTimer <= 0.0f) {
            self->flags.flag_7 = 1;
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(self, 1, 0);
            if (self->speed.target > 0.01f && self->landTimer <= 0.0f) {
                self->nextState = 2;
            }
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextState = 0;
        }
        RATCHET_SetOnGround__FP7RATCHETb(self, 1);
        break;
    case 68:
        self->field_373 = 1;
        BRAKE_TO(self, 0.0f);
        RATCHET_JumpApplyGrav__FP7RATCHETf(self, self->gravity);
        RATCHET_JumpSetPhase__FP7RATCHET(self);
        RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
        PLAYER_UpdateMovement__FP6PLAYER(self);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextState = 69;
            self->moby->mixer->rate = 0.1f;
        }
        break;
    case 69: {
        int near;

        self->field_373 = 1;
        BRAKE_TO(self, 0.0f);
        RATCHET_JumpApplyGrav__FP7RATCHETf(self, self->gravity);
        RATCHET_JumpSetPhase__FP7RATCHET(self);
        RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
        PLAYER_UpdateMovement__FP6PLAYER(self);
        near = RATCHET_isHeroNFramesFromGround__FP7RATCHET(self);
        if (near != 0) {
            if (near == 2) {
                RATCHET_SetInWaterState__FP7RATCHET(self);
            }
        }
        if (self->fallDistance > 340.0f) {
            self->nextState = 39;
        }
        RATCHET_JumpFallCheckLanding__FP7RATCHET(self);
        if (self->nextState == 5) {
            self->nextState = 70;
        }
        break;
    }
    case 70:
        if (self->weapon == 6) {
            BRAKE_TO(self, 0.0f);
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
                if (self->speed.target > 0.01f && self->landTimer <= 0.0f) {
                    self->nextState = 2;
                } else {
                    self->nextState = 0;
                }
            }
            RATCHET_SetOnGround__FP7RATCHETb(self, 1);
        } else {
            self->nextState = 0;
        }
        break;
    case 74:
        self->field_373 = 1;
        BRAKE_TO(self, 0.0f);
        RATCHET_JumpApplyGrav__FP7RATCHETf(self, self->gravity);
        RATCHET_JumpSetPhase__FP7RATCHET(self);
        RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
        PLAYER_UpdateMovement__FP6PLAYER(self);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextState = 75;
            self->moby->mixer->rate = 0.1f;
        }
        break;
    case 75: {
        int near;

        self->field_373 = 1;
        BRAKE_TO(self, 0.0f);
        RATCHET_JumpApplyGrav__FP7RATCHETf(self, self->gravity);
        RATCHET_JumpSetPhase__FP7RATCHET(self);
        RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
        PLAYER_UpdateMovement__FP6PLAYER(self);
        near = RATCHET_isHeroNFramesFromGround__FP7RATCHET(self);
        if (near != 0) {
            if (near == 2) {
                RATCHET_SetInWaterState__FP7RATCHET(self);
            }
        }
        if (self->fallDistance > 340.0f) {
            self->nextState = 39;
        }
        RATCHET_JumpFallCheckLanding__FP7RATCHET(self);
        if (self->nextState == 5) {
            self->nextState = 76;
        }
        break;
    }
    case 76:
        if (self->weapon == 7) {
            BRAKE_TO(self, 0.0f);
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
                if (self->speed.target > 0.01f && self->landTimer <= 0.0f) {
                    self->nextState = 2;
                } else {
                    self->nextState = 0;
                }
            }
            RATCHET_SetOnGround__FP7RATCHETb(self, 1);
        } else {
            self->nextState = 0;
        }
        break;
    case 12:
        MOBY_GetMobyAnimTime__FPC4Moby(self->moby);
        self->velocity.y += self->glideGravity;
        self->gravityMod = self->glideGravity - self->gravity;
        if (self->velocity.y < -0.38f) {
            self->velocity.y = -0.38f;
        }
        if (self->velocity.y < 0.0f) {
            StartFalling(self, 5.0f);
        }
        PLAYER_UpdateMovement__FP6PLAYER(self);
        if (RATCHET_JumpFallCheckLanding__FP7RATCHET(self)) {
            break;
        }
        RATCHET_CheckSwitchToHookshot__FP7RATCHET(self);
        self->speed.target = D_L03_00295F74;
        EASE(self->speed);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextState = 4;
        }
        break;
    case 7:
    case 8:
        if (self->state == 7) {
            self->velocity.y += self->gravity;
        } else {
            self->velocity.y += self->glideGravity;
        }
        LimitFall(&self->velocity.y, -0.38f);
        if (self->velocity.y < 0.0f) {
            StartFalling(self, 12.0f);
        }
        if (self->jumpPhase == 2) {
            self->flags.falling = 1;
        }
        RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
        PLAYER_UpdateMovement__FP6PLAYER(self);
        RATCHET_JumpCheckForGlide__FP7RATCHET(self);
        if (RATCHET_JumpFallCheckLanding__FP7RATCHET(self)) {
            break;
        }
        RATCHET_CheckSwitchToHookshot__FP7RATCHET(self);
        if (self->state == 7) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
                self->nextState = 4;
            }
        } else {
            self->speed.target = D_L03_00295F74;
            EASE(self->speed);
        }
        break;
    case 32: {
        float t = MOBY_GetMobyAnimTime__FPC4Moby(self->moby);

        if (t >= 1.1666666f) {
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(self, 1, 0);
            if (self->speed.target > 0.01f) {
                self->nextState = 2;
            }
            if (t < 2.3333333f) {
                self->moby->mixer->rate = 0.2f;
            } else {
                self->moby->mixer->rate = 1.0f;
            }
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextState = 0;
        }
        RATCHET_SetOnGround__FP7RATCHETb(self, 0);
        break;
    }
    case 71:
        if (self->weapon == 7) {
            self->forwardSpring.gain = 0.15f;
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            BRAKE_TO(self, 0.0f);
            PLAYER_UpdateMovement__FP6PLAYER(self);
            RATCHET_SetOnGround__FP7RATCHETb(self, 1);
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
                self->nextState = 72;
            }
        } else {
            self->nextState = 0;
        }
        break;
    case 72:
    case 73:
        if (self->weapon == 7) {
            float t = MOBY_GetMobyAnimTime__FPC4Moby(self->moby);

            if (t < 0.26666668f) {
                self->forwardSpring.gain = 0.15f;
                RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            }
            BRAKE_TO(self, 0.0f);
            PLAYER_UpdateMovement__FP6PLAYER(self);
            RATCHET_SetOnGround__FP7RATCHETb(self, 1);
            if (FIRE_BUTTON(controls->pressed)) {
                self->fireAgain = 1;
            }
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
                if (self->fireAgain && WEAPON_GetCurrWeapAmmo__FPC6PLAYER(self)) {
                    self->nextState = self->state == 72 ? 73 : 72;
                    GADGET_GetData__FUi(7)->ammo--;
                } else {
                    self->nextState = 0;
                    if (self->weaponMoby != 0 && self->weaponMoby->mode >= 4 && self->weaponMoby->mode < 254) {
                        self->weaponMoby->mode = 0;
                    }
                }
            } else if (t >= 0.33333334f && !self->fireAgain) {
                RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
                RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(self, 1, 0);
                if (self->speed.target > 0.01f) {
                    self->nextState = 2;
                }
            }
        } else {
            self->nextState = 0;
        }
        break;
    case 9: {
        float t = MOBY_GetMobyAnimTime__FPC4Moby(self->moby);

        if (self->weaponMoby != 0 && IsTrue(self->field_371 && HasWeapon(self, 1))) {
            if (self->field_360 != 1) {
                WrenchShared_PlaySwingSound__FP4Moby(self->weaponMoby);
            }
            if (MOBY_GetMobyAnim__FPC4Moby(self->weaponMoby) != 2 && !ANIM_IsBlending__FPC10ANIM_Mixer(self->weaponMoby->mixer)) {
                MOBY_SnapMobyAnim__FP4MobyUif(self->weaponMoby, 2, 0.0f);
                self->weaponMoby->mixer->rate = 1.6f;
            }
        }
        if (t < 0.4f) {
            self->forwardSpring.gain = 0.15f;
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
        }
        if (t >= 0.4f && t < 0.6666667f) {
            self->speed.target = 0.08f;
            EASE(self->speed);
        } else {
            BRAKE_TO(self, 0.0f);
        }
        PLAYER_UpdateMovement__FP6PLAYER(self);
        RATCHET_SetOnGround__FP7RATCHETb(self, 1);
        if (t >= 0.7f && t <= 1.0666667f) {
            if (controls->pressed & 0x20) {
                self->flags.nextSwing = 1;
            }
            if (self->flags.nextSwing && t > 0.8f) {
                self->nextState = 10;
                break;
            }
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextState = 0;
        }
        break;
    }
    case 10: {
        float t = MOBY_GetMobyAnimTime__FPC4Moby(self->moby);

        if (!self->field_372 && t > 0.06666667f) {
            self->field_372 = 1;
            if (self->weaponMoby != 0) {
                MOBY_SnapMobyAnim__FP4MobyUif(self->weaponMoby, 2, 0.0f);
                self->weaponMoby->mixer->rate = 1.6f;
            }
        }
        if (t < 0.26666668f) {
            self->forwardSpring.gain = 0.15f;
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
        }
        if (t >= 0.26666668f && t < 0.53333336f) {
            self->speed.target = 0.08f;
            EASE(self->speed);
        } else {
            BRAKE_TO(self, 0.0f);
        }
        PLAYER_UpdateMovement__FP6PLAYER(self);
        RATCHET_SetOnGround__FP7RATCHETb(self, 1);
        if (t >= 0.33333334f && t <= 0.9f) {
            if (controls->pressed & 0x20) {
                self->flags.nextSwing = 1;
            }
            if (self->flags.nextSwing && t > 0.6666667f) {
                self->nextState = 11;
                break;
            }
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextState = 0;
        }
        break;
    }
    case 11: {
        float t = MOBY_GetMobyAnimTime__FPC4Moby(self->moby);

        if (!self->field_372 && t > 0.2f) {
            self->field_372 = 1;
            if (self->weaponMoby != 0) {
                MOBY_SnapMobyAnim__FP4MobyUif(self->weaponMoby, 2, 0.0f);
                self->weaponMoby->mixer->rate = 1.6f;
            }
        }
        if (t < 0.16666667f) {
            self->forwardSpring.gain = 0.15f;
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
        }
        if (t >= 0.16666667f && t < 0.6f) {
            self->speed.target = 0.08f;
            EASE(self->speed);
        } else {
            BRAKE_TO(self, 0.0f);
        }
        PLAYER_UpdateMovement__FP6PLAYER(self);
        RATCHET_SetOnGround__FP7RATCHETb(self, 1);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextState = 0;
        }
        break;
    }
    case 18: {
        float t;

        RATCHET_SetOnGround__FP7RATCHETb(self, 1);
        t = MOBY_GetMobyAnimTime__FPC4Moby(self->moby);
        if (!ANIM_IsBlending__FPC10ANIM_Mixer(self->moby->mixer) && t > 0.8333333f) {
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(self, 1, 0);
            if (self->speed.target > 0.01f) {
                self->nextState = 2;
            }
        } else {
            VEC4 dir;

            self->controlStrength = 1.0f;
            if (t < 0.4f) {
                self->speed.target = 0.05f;
            } else {
                self->speed.target = 0.0f;
            }
            EASE(self->speed);
            Copy((VEC3 *)&dir, &self->hitDirection);
            dir.y = 0.0f;
            dir.w = 0.0f;
            Normalize((VEC3 *)&dir);
            PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(self, &dir, self->speed.value);
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextState = 0;
        }
        break;
    }
    case 19: {
        {
            VEC4 dir;

            RATCHET_JumpApplyGrav__FP7RATCHETf(self, self->gravity);
            RATCHET_JumpSetPhase__FP7RATCHET(self);
            self->controlStrength = 1.0f;
            if (MOBY_GetMobyAnimTime__FPC4Moby(self->moby) < 0.33333334f) {
                self->speed.target = 0.05f;
            } else {
                self->speed.target = 0.0f;
            }
            EASE(self->speed);
            SetDirection(&dir, &self->hitDirection);
            PLAYER_UpdateMovement_manual__FP6PLAYERP4VEC4f(self, &dir, self->speed.value);
            RATCHET_JumpFallCheckLanding__FP7RATCHET(self);
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
                self->nextState = 4;
                self->field_AEC = 0.0f;
            }
        }
        break;
    }
    case 20:
        if (IsTrue(self->weaponMoby != 0 && self->field_371 && HasWeapon(self, 1))) {
            if (MOBY_GetMobyAnim__FPC4Moby(self->weaponMoby) != 3 && !ANIM_IsBlending__FPC10ANIM_Mixer(self->weaponMoby->mixer)) {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->weaponMoby, 3, 0.2f, 0, 1, 0.0f);
            }
        }
        BOLTCRANK_Update__FP7RATCHET(self);
        PLAYER_UpdateOrientation__FP6PLAYER(self);
        return;
    case 22:
        LEDGEGRAB_Update__FP7RATCHET(self);
        PLAYER_UpdateOrientation__FP6PLAYER(self);
        return;
    case 23:
        ZIPLINE_Update__FP7RATCHET(self);
        PLAYER_UpdateOrientation__FP6PLAYER(self);
        return;
    case 48:
        self->flags.flag_28 = 0;
        GRINDRAIL_Update__FP7RATCHET(self);
        return;
    case 24:
        SLIDE_Update__FP7RATCHET(self);
        return;
    case 25:
        SWIM_Update__FP7RATCHET(self);
        break;
    case 29:
        self->flags.flag_28 = 0;
        MAGNABOOTS_Update__FP7RATCHET(self);
        return;
    case 33:
        HOOKSHOT_Update__FP7RATCHET(self);
        return;
    case 31: {
        float offset;
        float radius;

        if (self->nextState != -1) {
            FIRSTPERSON_ExitState__FP6PLAYERb(self, 0);
            return;
        }
        FIRSTPERSON_GetPlayerCollisionBounds__FP6PLAYERPfT1(self, &offset, &radius);
        RATCHET_CollisionSphere__FP7RATCHETfffii(self, offset, radius, 0.0f, 0x68, 0);
        if (self->weaponMoby != 0) {
            FIRSTPERSON_Update__FP6PLAYERP7MATRIX4(self, self->weaponMoby);
        } else {
            FIRSTPERSON_Update__FP6PLAYERP7MATRIX4(self, 0);
        }
        if (g_outOfAmmoSound != 0 && self->weaponMoby != 0 && FIRE_BUTTON(self->controls.pressed)) {
            if (GADGET_CanRunOutOfAmmo__FUi(self->weapon) && !WEAPON_GetCurrWeapAmmo__FPC6PLAYER(self)) {
                MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(self->weaponMoby, g_outOfAmmoSound, 0, 0, 0, 0, 0, 0);
            }
        }
        if (self->weapon == 22 && FIRE_BUTTON(self->controls.held)) {
            if (self->weaponMoby != 0 && Hypershot_GetTarget__FP4Moby(self->weaponMoby)) {
                FIRSTPERSON_ExitState__FP6PLAYERb(self, 0);
                self->nextState = 33;
                self->field_373 = 1;
                return;
            }
        }
        if (self->weaponMoby != 0 && self->weapon == 1 && (self->controls.held & 0x20)) {
            Wrench_StartWrenchThrow__FP4Moby(self->weaponMoby);
        }
        RATCHET_SetOnGround__FP7RATCHETb(self, 0);
        if (self->nextState != -1) {
            FIRSTPERSON_ExitState__FP6PLAYERb(self, 0);
            return;
        }
        if (FIRSTPERSON_CheckExitState__FP6PLAYER(self)) {
            self->nextState = 0;
            return;
        }
        self->flags.canFire = FIRSTPERSON_CanFireGun__FP6PLAYER(self);
        return;
    }
    case 35:
        self->forwardSpring.velocity.x = 0.0f;
        self->speed.value = self->speed.target = self->speed.speed = self->forwardSpring.velocity.x;
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(10.0f, 100, 1.5f * (1.0f / 25.0f), 0);
        CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(0.75f, 100, 0.25f * (1.0f / 25.0f), 0);
        self->deathTimer -= 1.0f;
        if (self->deathTimer <= 30.0f) {
            FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 32, 32, 6, 0);
        }
        if (self->deathTimer <= 0.0f) {
            self->deathTimer = 0.0f;
            Copy4(&self->forwardSpring.value, &self->restartForward);
            Copy4(&self->forwardSpring.target, &self->restartForward);
            self->field_14C = self->field_150 = self->field_154 = 0.0f;
            self->height.value = self->height.target = self->pos.y;
            self->height.speed = 0.0f;
            self->jumpPhase = 0;
            AimCameraAlong(&self->forwardSpring.value);
            CAMDRIVER_RestoreDistance__Fif16CamPropertyBlend(100, 1.0f, 3);
            PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(self);
        }
        break;
    case 36:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->state = 41;
            self->deathTimer = 10.0f;
        }
        break;
    case 41:
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 32, 32, 6, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv() || (self->deathTimer -= 1.0f) <= 0.0f) {
            self->field_274 = 0.0f;
            self->nextState = 0;
            MOBY_SnapMobyAnim__FP4MobyUif(self->moby, 0, self->field_274);
            PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(self);
        } else if ((self->deathTimer -= 1.0f) <= 0.0f) {
            PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(self);
        }
        break;
    case 38: {
        Moby *moby;

        RATCHET_UpdateDeathCamera__FP6PLAYER(self);
        moby = self->moby;
        if (GU_Fall__FP4VEC3fT0fii(&self->pos, g_plr_coll_sphr_rad, &self->velocity, 0.012f, 0x228, 0x200)) {
            PLAY_ANIM(self, 6, 0.125f);
        }
        if (MOBY_GetMobyAnim__FPC4Moby(moby) == 6) {
            if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
                PLAY_ANIM(self, 62, 0.125f);
            }
        }
    }
        /* fall through */
    case 39:
        self->moby->timer += 1.0f;
        if (self->moby->timer < 60.0f) {
            break;
        }
        if (IsPauselessGame()) {
            UPDATE_SetGameMode__F14GAME_MODE_LISTUi(4, 0);
            SCRNQUICKSEL_RefreshNoQuickSelect__FUi(20);
        }
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 32, 32, 6, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
            self->field_274 = 0.0f;
            self->nextState = 0;
            MOBY_SnapMobyAnim__FP4MobyUif(self->moby, 0, self->field_274);
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
            PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(self);
        }
        break;
    case 37:
        if (MOBY_GetMobyAnim__FPC4Moby(self->moby) != 61) {
            PLAY_ANIM(self, 61, 0.125f);
        }
        if (MOBY_GetMobyAnimTime__FPC4Moby(self->moby) >= 0.8f) {
            FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 32, 32, 6, 0);
            if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
                self->field_274 = 0.0f;
                self->nextState = 0;
                self->anim = 0;
                MOBY_SnapMobyAnim__FP4MobyUif(self->moby, 0, self->field_274);
                PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(self);
            }
        }
        break;
    case 40:
        RATCHET_UpdateDeathCamera__FP6PLAYER(self);
        if ((self->moby->timer += 1.0f / 50.0f) >= 2.0f) {
            FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 32, 32, 6, 0);
            if (FADEOVERLAY_IsAtFinalUpAlpha__Fv()) {
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
                self->field_274 = 0.0f;
                self->nextState = 0;
                self->anim = 0;
                MOBY_SnapMobyAnim__FP4MobyUif(self->moby, 0, self->field_274);
                PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(self);
            }
        }
        self->pos.y -= 1.0f / 50.0f;
        break;
    case 42:
        if (self->moby->flags & 0x200000) {
            self->state = -1;
            self->nextState = 36;
            self->moby->flags &= ~0x200000;
            RATCHET_ChangeStates__FP7RATCHET(self);
        }
        return;
    case 52: {
        float distance;

        {
            CollSurfaceInfo info;
            VEC3 start;
            int kind;

            self->height.target = RandomRange(D_L03_00296054, g_ratchet_float_y_vel_max);
            Copy(&start, &self->pos);
            start.y += 1.0f;
            kind = 1;
            if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(&distance, &info, &start, &G_UpVector, 100.0f, 0x200, kind, 0, 0)) {
                if (self->floatPhase == 0) {
                    if (distance <= 3.3f) {
                        self->floatPhase = 1;
                        break;
                    }
                } else if (self->floatPhase == 1) {
                    if (distance >= 3.5f) {
                        self->floatPhase = 0;
                        break;
                    }
                    self->height.target = -self->height.target;
                }
            }
            GU_AccelDescelFrameCorrect__FPffT0fff(&self->height.value, self->height.target, &self->height.speed, 0.02f, 0.2f, 1000.0f);
            self->pos.y += self->height.value;
            RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
            PLAYER_UpdateMovement__FP6PLAYER(self);
            if (self->controls.magnitude != 0.0f) {
                float roll;
                float least;
                float most;

                NormalizeFast((VEC3 *)&self->forwardSpring.target, (const VEC3 *)&self->forwardSpring.target);
                roll = DotXZ(&self->forwardSpring.value, &self->forwardSpring.target);
                least = -1.0f;
                most = 1.0f;
                roll = *Clamp(&roll, &least, &most);
                roll = acosf(roll);
                if (roll > g_ratchet_float_max_roll_ang) {
                    roll = g_ratchet_float_max_roll_ang;
                }
                if (GU_IsPointToLeft__H2Z4VEC4Z4VEC4_PCX01PCX11_b(&self->forwardSpring.value, &self->forwardSpring.target)) {
                    roll = -roll;
                }
                VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&self->up, (const VEC3 *)&self->row[1], (VEC3 *)&self->row[2], roll);
            } else {
                Copy(&self->up, &G_UpVector);
            }
        }
        break;
    }
    case 53:
        Copy(&self->up, &G_UpVector);
        self->nextState = 4;
        break;
    case 54: {
        float height;
        float angle;
        int status;

        RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
        RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(self, 0, 0);
        if (self->speed.target != 0.0f) {
            self->nextState = 2;
        }
        if (self->weaponMoby->mode != 10) {
            self->nextState = 0;
            PLAY_ANIM(self, 0, 0.2f);
        }
        height = 0.0f;
        angle = 0.0f;
        if (PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(self, &height, 0.5f, g_plr_line_coll_y_ofs, &angle, &status,
                &self->jumpDirection) == 1) {
            self->nextState = 2;
        } else {
            self->height.target = height;
            EASE(self->height);
            self->pos.y = self->height.value;
        }
        break;
    }
    case 56:
        RATCHET_JumpApplyGrav__FP7RATCHETf(self, self->gravity + self->gravityMod);
        RATCHET_JumpSetPhase__FP7RATCHET(self);
        Add(&self->pos, &self->velocity);
        if (self->velocity.y < 0.0f && MOBY_GetMobyAnim__FPC4Moby(self->moby) != 5) {
            PLAY_ANIM(self, 5, 0.125f);
        }
        if (RATCHET_JumpFallCheckLanding__FP7RATCHET(self)) {
            self->gravity = -0.012f;
        }
        self->controlStrength = self->controls.magnitude;
        if (self->controlStrength < 0.3f) {
            CopyXZ(&self->forwardSpring.target, &self->velocity);
            self->forwardSpring.target.y = 0.0f;
            NormalizeOr((VEC3 *)&self->forwardSpring.target, (const VEC3 *)&self->forwardSpring.target, (const VEC3 *)&self->row[2]);
            self->controlStrength = 1.0f;
        } else {
            CopyXZ(&self->forwardSpring.target, (const VEC3 *)&self->controls.direction);
            self->forwardSpring.target.y = 0.0f;
            Normalize((VEC3 *)&self->forwardSpring.target);
        }
        PLAYER_SlerpForwardGainDamp__FP6PLAYER(self);
        break;
    case 58:
        RATCHET_SetOnGround__FP7RATCHETb(self, 1);
        if (MOBY_GetMobyAnimTime__FPC4Moby(self->moby) >= 0.6666667f) {
            self->nextState = 0;
        }
        break;
    case 60:
        RATCHET_UpdateGetHitFlatten__FP7RATCHET(self);
        break;
    case 43: {
        float t = MOBY_GetMobyAnimTime__FPC4Moby(self->moby);
        float duration = MOBY_GetMobyAnimDuration__FPC4MobyUi(self->moby, MOBY_GetMobyAnim__FPC4Moby(self->moby));

        t = t / duration;
        self->pos.y = (self->height.target - self->height.value) * t + self->height.value;
        self->deathTimer += 1.0f;
        if (self->deathTimer >= 60.0f) {
            self->state = 41;
            self->deathTimer = 10.0f;
        }
        break;
    }
    case 63: {
        float t;
        float curve;
        float root;

        if (!D_L03_003D5AA4) {
            D_L03_003D5AA4 = 1;
            D_L03_003D5AA0 = D_L03_00296070.value;
        }
        t = self->jumpTime / self->jumpLength;
        if (t > D_L03_00296074) {
            if (t > D_L03_00296080) {
                self->jumpTime += D_L03_00296084 * (1.0f / 25.0f);
                D_L03_003D5AA0 = D_L03_00296088.value;
            } else {
                self->jumpTime += D_L03_00296078 * (1.0f / 25.0f);
                D_L03_003D5AA0 = D_L03_0029607C.value;
            }
        } else {
            self->jumpTime += D_L03_0029606C * (1.0f / 25.0f);
            D_L03_003D5AA0 = D_L03_00296070.value;
        }
        curve = fabsf(tanf(D_L03_00296068 * (t * 2.0f - 1.0f)));
        root = sqrtf(curve);
        self->velocity.y = D_L03_00296064 * (curve * 2.0f * root + -1.0f) * D_L03_003D5AA0;
        if (self->velocity.y < -0.38f) {
            self->velocity.y = -0.38f;
        }
        if (self->jumpTime >= self->jumpLength) {
            StartFalling(self, 12.0f);
        }
        if (self->jumpPhase == 2) {
            self->flags.falling = 1;
        }
        RATCHET_UpdateControlsNormal_Analog__FP7RATCHET(self);
        PLAYER_UpdateMovement__FP6PLAYER(self);
        RATCHET_JumpCheckForGlide__FP7RATCHET(self);
        if (RATCHET_JumpFallCheckLanding__FP7RATCHET(self)) {
            break;
        }
        RATCHET_CheckSwitchToHookshot__FP7RATCHET(self);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(self->moby, 1)) {
            self->nextState = 4;
        }
        break;
    }
    case 59:
        return;
    }
    RATCHET_defaultUpdate__FP7RATCHET(self);
}
