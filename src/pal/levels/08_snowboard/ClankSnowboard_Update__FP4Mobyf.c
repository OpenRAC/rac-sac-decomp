/* ClankSnowboard_Update__FP4Mobyf -- 1816 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates Clank's snowboard: the ammo counter, the movement, the jumps and the animation that
 * follows them, the snow trail, spray and sound behind the board, and the blend between its two
 * animations.
 *
 * When the board is higher than one frame before, the snow trail moves along with it. As in the retail
 * code, the matrix of that move is first set to the identity and is then overwritten before anything reads it.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    struct Moby *mobies;                    /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

static __inline__ void Set3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

#define POS(m) ((VEC3 *)&(m)->matrix.pos)
#define LEFT(m) ((VEC3 *)&(m)->matrix.left)
#define UP(m) ((VEC3 *)&(m)->matrix.up)
#define FORWARD(m) ((VEC3 *)&(m)->matrix.forward)

typedef struct AnimBlend {
    float weight;                           /* 0x00 */
    float rest;                             /* 0x04 */
} AnimBlend;

typedef struct AnimNode {
    char pad_00[0x28];
    AnimBlend *blend;                       /* 0x28 */
} AnimNode;

typedef struct AnimPose {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} AnimPose;

typedef struct SnowboardState {
    VEC3 up;                                /* 0x000 */
    VEC3 normal;                            /* 0x00C */
    char pad_018[6];
    unsigned char onGround;                 /* 0x01E */
    char pad_01F[0xD];
    float speed;                            /* 0x02C */
    char pad_030[0x14];
    VEC3 velocity;                          /* 0x044 */
    char pad_050[0x24];
    int vehicleFlags;                       /* 0x074 */
    char pad_078[0x15C - 0x78];
    int anim;                               /* 0x15C */
    char pad_160[0xC];
    int flags;                              /* 0x16C */
    int ammo;                               /* 0x170 */
    int mixDelay;                           /* 0x174 */
    int spray[2];                           /* 0x178 */
    char trail[0x1C];                       /* 0x180 */
    u32 sound;                              /* 0x19C */
    AnimNode *animation;                    /* 0x1A0 */
} SnowboardState;

typedef struct PLAYER {
    char pad_00[0x98];
    u32 pressed;                            /* 0x98 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const MATRIX4 g_identityMatrix;
extern u32 G_invalidSoundHandle;
extern const float g_cvSpeedBrake;
extern const float g_cvSpeedMax;
extern const char g_csSoundHandle[];
extern MATRIX4 D_L08_00321888;
extern int D_L08_003218C8;
extern const char D_L08_00224350[];
extern const char D_L08_00321938[];
extern void HUD_SetAmmoCounterIcon__Fi(int icon);
extern void HUD_SetAmmoCounterAmmount__Fi(int amount);
extern void HUD_SetAmmoCounterMaxAmmo__Fi(int amount);
extern void HUD_ShowAmmoCounter__Fi(int frames);
extern void HUD_HideBoltCounter__FUi(u32 reason);
extern void ClankSnowboard_UpdateMotion__FP4MobyP4VEC3(Moby *moby, VEC3 *motion);
extern void ClankSnowboard_UpdateJump__FP4Moby(Moby *moby);
extern void ClankSnowboard_UpdateDash__FP4Moby(Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void ClankSnowboard_SnapToMixedAnim__FP4Moby(Moby *moby);
extern void ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(Moby *moby, int anim);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(u32 color, unsigned char up, unsigned char down, unsigned char hold, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(PLAYER *player);
extern int ClankSnowboard_Collision__FP4Moby(Moby *moby);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern int VehicleTunnel_IsActive__Fv(void);
extern void SnowEffects_UpdateSnow__FPC4VEC3(const VEC3 *velocity);
extern void ClankVehicle_UpdateCamera__FP4Moby(Moby *moby);
extern void ClankVehicle_UpdatePredictor__FP4Moby(Moby *moby);
extern void ClankVehicle_Moved__FP4Moby(Moby *moby);
extern void VehicleSection_UpdateActive__FP4Moby(Moby *moby);
extern int VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *matrix);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void SnowTrail_Transform__FP9SnowTrailPC7MATRIX4(void *trail, const MATRIX4 *matrix);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern u32 MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, u32 anim);
extern void SnowTrail_Update__FP9SnowTrailPC4VEC3N21PC15SnowTrailConfigfb(void *trail, const VEC3 *pos, const VEC3 *up, const VEC3 *look, const void *config, float alpha, int restart);
extern u32 MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const void *sound, float volume, float pitch, int follow, float range, unsigned char channel, int flag);
extern void SOUND_SetPitchScale__FUif(u32 sound, float scale);
extern void MOBY_StopSound__FUi(u32 sound);
extern void SnowSpray_Update__FP9SnowSprayPC7MATRIX4PC4VEC3fPC15SnowSprayConfig(void *spray, const MATRIX4 *matrix, const VEC3 *velocity, float speed, const void *config);

static __inline__ int IsAnim(const SnowboardState *state, int anim)
{
    return state->anim == anim;
}

static __inline__ int IsMoving(const SnowboardState *state)
{
    return !IsAnim(state, 0xE);
}

/* The one-byte result of a C++ bool function. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsCarving(const SnowboardState *state)
{
    Bool carving;

    carving.value = 0;
    if (state->onGround && !IsAnim(state, 0xB) && !IsAnim(state, 0xF))
        carving.value = IsMoving(state);
    return carving;
}

static __inline__ int IsRiding(const SnowboardState *state)
{
    return state->anim < 5;
}

void ClankSnowboard_Update__FP4Mobyf(Moby *self, float dt)
{
    SnowboardState *state = self->state;
    PLAYER *player;
    int hit;
    int sliding;
    VEC3 motion;

    HUD_SetAmmoCounterIcon__Fi(0x3F);
    HUD_SetAmmoCounterAmmount__Fi(state->ammo);
    HUD_SetAmmoCounterMaxAmmo__Fi(8);
    HUD_ShowAmmoCounter__Fi(0x4B);
    HUD_HideBoltCounter__FUi(3);
    player = g_pActivePlayer;
    Set3(&state->velocity, 0.0f, 0.0f, 0.0f);
    ClankSnowboard_UpdateMotion__FP4MobyP4VEC3(self, &motion);
    ClankSnowboard_UpdateJump__FP4Moby(self);
    ClankSnowboard_UpdateDash__FP4Moby(self);
    if ((state->anim == 0xA || state->anim == 0xB) && MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        state->mixDelay = 0xC;
        state->vehicleFlags &= ~1;
        ClankSnowboard_SnapToMixedAnim__FP4Moby(self);
    } else if (state->anim == 0x10 && MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        if (state->onGround)
            ClankSnowboard_SnapToMixedAnim__FP4Moby(self);
        else
            ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(self, 6);
    } else if (state->anim == 0xF && MOBY_CheckMobyAnimDone__FPC4Mobyb(self, 1)) {
        state->vehicleFlags |= 2;
    }
    if (state->vehicleFlags & 2) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv())
            PLAYER_PlayerIsDeadRequestLevelRestart__FP6PLAYER(g_pActivePlayer);
    }
    hit = ClankSnowboard_Collision__FP4Moby(self);
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(LEFT(self), FORWARD(self), &state->up, &motion);
    Copy3(UP(self), &state->up);
    if (!(state->vehicleFlags & 1) && (player->pressed & 0x40) && state->ammo > 0) {
        ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(self, 0x10);
        state->flags |= 8;
        self->pose->speed = 2.0f;
    }
    if (!VehicleTunnel_IsActive__Fv())
        SnowEffects_UpdateSnow__FPC4VEC3(&state->velocity);
    ClankVehicle_UpdateCamera__FP4Moby(self);
    sliding = 0;
    ClankVehicle_UpdatePredictor__FP4Moby(self);
    ClankVehicle_Moved__FP4Moby(self);
    VehicleSection_UpdateActive__FP4Moby(self);
    if (!D_L08_003218C8) {
        D_L08_00321888 = g_identityMatrix;
        D_L08_003218C8 = 1;
    }
    {
        int raised = D_L08_00321888.pos.y < self->matrix.pos.y;
        MATRIX4 delta = g_identityMatrix;

        if (raised) {
            MATRIX4 inverse;

            VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&inverse, &D_L08_00321888);
            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&delta, &inverse, &self->matrix);
            SnowTrail_Transform__FP9SnowTrailPC7MATRIX4(state->trail, &delta);
        }
        D_L08_00321888 = self->matrix;
    }
    if (hit) {
        state->flags |= 0x10;
    } else if (IsCarving(state).value) {
        float alpha = 1.0f;

        sliding = 1;
        if (state->anim == 0xD) {
            alpha = 3.0f;
        } else if (state->anim == 0xC) {
            float done = MOBY_GetMobyAnimTime__FPC4Moby(self);

            done = done / MOBY_GetMobyAnimDuration__FPC4MobyUi(self, MOBY_GetMobyAnim__FPC4Moby(self));
            alpha = done * 2.0f + alpha;
        }
        SnowTrail_Update__FP9SnowTrailPC4VEC3N21PC15SnowTrailConfigfb(state->trail, POS(self), &state->normal, FORWARD(self), D_L08_00224350, alpha, (state->flags >> 4) & 1);
        state->flags &= ~0x10;
    }
    if (sliding) {
        float pitch;

        if (state->sound == G_invalidSoundHandle)
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, g_csSoundHandle, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        pitch = state->speed - g_cvSpeedBrake;
        pitch = pitch / (g_cvSpeedMax - g_cvSpeedBrake);
        SOUND_SetPitchScale__FUif(state->sound, pitch * 0.45f + 0.8f);
    } else if (state->sound != G_invalidSoundHandle) {
        MOBY_StopSound__FUi(state->sound);
        state->sound = G_invalidSoundHandle;
    }
    if (state->onGround)
        SnowSpray_Update__FP9SnowSprayPC7MATRIX4PC4VEC3fPC15SnowSprayConfig(state->spray, &self->matrix, &state->velocity, state->speed, D_L08_00321938);
    HUD_ShowAmmoCounter__Fi(0x4B);
    state->mixDelay--;
    if ((state->flags & 3) == 2 || (unsigned char)IsRiding(state)) {
        AnimNode *node = state->animation;
        float weight = node->blend->weight;

        weight -= 0.2f;
        if (weight < 0.0f)
            weight = 0.0f;
        node->blend->weight = weight;
        node->blend->rest = 1.0f - weight;
    } else {
        AnimNode *node = state->animation;
        float weight = node->blend->weight;

        weight += 0.2f;
        if (weight > 1.0f)
            weight = 1.0f;
        node->blend->weight = weight;
        node->blend->rest = 1.0f - weight;
    }
}
