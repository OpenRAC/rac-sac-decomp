/* ClankHoverBoat_Update__FP4Mobyf -- 1112 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the hover boat for one frame: the sinking wreck or the normal motion,
 * then jump, collision, orientation, camera, weapons, engine sound and scale.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
typedef struct SOUND_ASSET_HANDLE { int handle; } SOUND_ASSET_HANDLE;
typedef struct SoundCrossfader { int data[4]; unsigned char active; } SoundCrossfader;
typedef struct SoundCrossfaderConfig { int data[3]; } SoundCrossfaderConfig;

typedef struct PLAYER {
    char pad_00[0x274];
    float health;                       /* 0x274 */
    float maxHealth;                    /* 0x278 */
} PLAYER;

typedef struct ApeObj {
    char pad_00[0xA0];
    unsigned long long word;            /* 0xA0, blend alpha in bits 41..48 */
} ApeObj;

typedef struct HoverBoat {
    VEC3 up;                            /* 0x00 */
    char pad_0C[0x12];
    unsigned char onGround;             /* 0x1E */
    char pad_1F[0xD];
    float speed;                        /* 0x2C */
    char pad_30[4];
    VEC3 push;                          /* 0x34 */
    char pad_40[4];
    VEC3 velocity;                      /* 0x44 */
    char pad_50[0x24];
    int flags;                          /* 0x74 */
    char pad_78[0x168];
    float hydrofoilHeight;              /* 0x1E0 */
    char pad_1E4[0x80];
    VEC3 lastPos;                       /* 0x264 */
    unsigned char sinking;              /* 0x270 */
    SoundCrossfader engine;             /* 0x274 */
} HoverBoat;

typedef struct Moby {
    MATRIX4 matrix;                     /* 0x00 */
    char pad_40[0xC];
    ApeObj *object;                     /* 0x4C */
    char pad_50[8];
    HoverBoat *state;                   /* 0x58 */
} Moby;

extern PLAYER *g_pActivePlayer;
extern SOUND_ASSET_HANDLE g_l06rSoundHandle[];
extern const char D_L17_0022D530[];             /* "ht_use_rl_to_ram" */
extern const SoundCrossfaderConfig D_L17_001FA058;
extern float D_L17_001FA064;
extern float g_cvSpeedBrake;
extern float g_cvSpeedMax;
extern float G_cvhScale;

extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void HUD_SetMaxHealth__Ff(float health);
extern void HUD_SetCurrentHealth__Ff(float health);
extern void PLAYER_Enable__Fb(int enable);
extern void ClankHoverBoat_UpdatePush__FP4Moby(Moby *moby);
extern void ClankVehicleHover_UpdateMotion__FP4MobyP4VEC3(Moby *moby, VEC3 *look);
extern void ClankHoverBoat_UpdateHydrofoil__FP4Moby(Moby *moby);
extern void ClankVehicleHover_UpdateJump__FP4Moby(Moby *moby);
extern void ClankVehicleHover_UpdateAnim__FP4Moby(Moby *moby);
extern int ClankVehicle_Collision__FP4MobyPb(Moby *moby, unsigned char *hit);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float distance, unsigned char group, int loop);
extern void VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(VEC3 *left, VEC3 *at, const VEC3 *up, const VEC3 *look);
extern void ClankVehicle_UpdateCamera__FP4Moby(Moby *moby);
extern void VehicleSection_UpdateActive__FP4Moby(Moby *moby);
extern void ClankVehicle_UpdatePredictor__FP4Moby(Moby *moby);
extern void ClankVehicleHover_UpdateWeapons__FP4Mobyb(Moby *moby, int active);
extern void SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(SoundCrossfader *fader, Moby *moby, const SOUND_ASSET_HANDLE *sound, const SoundCrossfaderConfig *config, float volume);
extern void SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(SoundCrossfader *fader, const SoundCrossfaderConfig *config, float speed);
extern void SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig(SoundCrossfader *fader, const SoundCrossfaderConfig *config);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void ClankVehicle_Moved__FP4Moby(Moby *moby);
extern void ClankVehicleHover_MoveSkybox__FP4Moby(Moby *moby);
extern int MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(Moby *moby, void (*callback)(Moby *), int stage);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

static __inline__ const SOUND_ASSET_HANDLE *GetSound(const SOUND_ASSET_HANDLE *sounds, int index)
{
    return &sounds[index];
}

static __inline__ void SetVec(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void ScaleVec(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void AddVec(VEC3 *v, const VEC3 *other)
{
    v->x += other->x;
    v->y += other->y;
    v->z += other->z;
}

static __inline__ int Approach(int from, int to, float rate)
{
    return (int)((to - from) * rate) + from;
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static __inline__ float ClampValue(const float *value, float low, float high)
{
    return *Clamp(value, &low, &high);
}

static __inline__ int GetBlendAlpha(const ApeObj *object)
{
    return (unsigned char)(object->word >> 41);
}

static __inline__ void SetBlendAlpha(ApeObj *object, unsigned char alpha)
{
    unsigned long long mask = ~(0xFFULL << 41);

    object->word = (object->word & mask) | ((unsigned long long)alpha << 41);
}

void ClankHoverBoat_Update__FP4Mobyf(Moby *moby, float dt)
{
    HoverBoat *boat = moby->state;
    PLAYER *player;
    VEC3 look;
    unsigned char wasOnGround;
    float speed;

    if (!HUDHELP_WasShown__Fi(-0xA9)) {
        SHOW_HELP(D_L17_0022D530, -0xA9);
    }
    player = g_pActivePlayer;
    SetVec(&boat->velocity, 0.0f, 0.0f, 0.0f);
    moby->matrix.pos.y -= boat->hydrofoilHeight;

    if (boat->sinking) {
        ScaleVec(&boat->push, 0.81f);
        AddVec(&moby->matrix.pos, &boat->push);
        moby->matrix.pos.y -= 2.0f * (1.0f / 25.0f);
        HUD_SetMaxHealth__Ff(player->maxHealth);
        HUD_SetCurrentHealth__Ff(player->health);
        PLAYER_Enable__Fb(0);
        SetVec(&look, 1.0f, 0.0f, 0.0f);
        if (moby->object) {
            SetBlendAlpha(moby->object, Approach(GetBlendAlpha(moby->object), 0, D_L17_001FA064));
        }
        if (moby->matrix.pos.y <= -1.25f) {
            boat->flags |= 2;
        }
    } else {
        if (moby->object) {
            SetBlendAlpha(moby->object, 0xFF);
        }
        ClankHoverBoat_UpdatePush__FP4Moby(moby);
        ClankVehicleHover_UpdateMotion__FP4MobyP4VEC3(moby, &look);
    }

    ClankHoverBoat_UpdateHydrofoil__FP4Moby(moby);
    wasOnGround = boat->onGround;
    ClankVehicleHover_UpdateJump__FP4Moby(moby);
    if (!wasOnGround && boat->onGround) {
        MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, GetSound(g_l06rSoundHandle, 12), 1.0f, 1.0f, 1, 1.0f, 0, 0);
    }
    ClankVehicleHover_UpdateAnim__FP4Moby(moby);
    if (!boat->sinking) {
        ClankVehicle_Collision__FP4MobyPb(moby, 0);
    }
    VEC_LookUpAtLeft__FP4VEC3T0PC4VEC3T2(&moby->matrix.left, &moby->matrix.at, &boat->up, &look);
    CopyVec(&moby->matrix.up, &boat->up);
    ClankVehicle_UpdateCamera__FP4Moby(moby);
    CopyVec(&boat->lastPos, &moby->matrix.pos);
    VehicleSection_UpdateActive__FP4Moby(moby);
    ClankVehicle_UpdatePredictor__FP4Moby(moby);
    ClankVehicleHover_UpdateWeapons__FP4Mobyb(moby, boat->onGround);

    speed = (boat->speed - g_cvSpeedBrake) / (g_cvSpeedMax - g_cvSpeedBrake);
    speed = ClampValue(&speed, 0.0f, 1.0f);
    if (boat->onGround) {
        if (!boat->engine.active) {
            SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(&boat->engine, moby, GetSound(g_l06rSoundHandle, 46), &D_L17_001FA058, 1.0f);
        }
        SoundCrossfader_Update__FP15SoundCrossfaderPC21SoundCrossfaderConfigf(&boat->engine, &D_L17_001FA058, speed);
    } else if (boat->engine.active) {
        SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig(&boat->engine, &D_L17_001FA058);
    }
    moby->matrix.pos.y += boat->hydrofoilHeight;
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &moby->matrix, G_cvhScale, G_cvhScale, G_cvhScale);
    ClankVehicle_Moved__FP4Moby(moby);
    MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(moby, ClankVehicleHover_MoveSkybox__FP4Moby, 0);
}
