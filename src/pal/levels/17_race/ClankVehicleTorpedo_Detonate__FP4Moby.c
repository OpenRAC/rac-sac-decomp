/* ClankVehicleTorpedo_Detonate__FP4Moby -- 504 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Damages everything near the torpedo, shows a hint when something was hit, plays the
 * explosion with its splash and spray, and destroys the torpedo.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC3 left; float lw; VEC3 up; float uw; VEC3 at; float aw; VEC3 pos; float pw; } MATRIX4;
struct Moby;
typedef struct ApeGeomDef { char data[4]; } ApeGeomDef;

typedef struct MobyForm {
    int field_00;
    const ApeGeomDef *geom;         /* 0x04 */
    char pad_08[0xC];
    void *field_14;                 /* 0x14 */
    char pad_18[8];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    int field_00;
    const MobyForm *forms;          /* 0x04 */
    int field_08;
    struct Moby *mobys;             /* 0x0C */
    char pad_10[0x20];
    unsigned int id;                /* 0x30 */
    char pad_34[8];
    unsigned int mobyCount;         /* 0x3C */
} MobyType;

typedef struct Moby {
    MATRIX4 mat;                    /* 0x00 */
    const MobyType *type;           /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char state;            /* 0x45 */
    unsigned char substate;         /* 0x46 */
    unsigned char field_47;
    char pad_48[0xC];
    void *data;                     /* 0x54 */
    void *vars;                     /* 0x58 */
    unsigned int group;             /* 0x5C */
    char pad_60[4];
    union {
        unsigned int flags;         /* 0x64 */
        struct { unsigned char low; } flagBytes;
    } u;
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *v) { out->x = v->x; out->y = v->y; out->z = v->z; }
typedef struct MATRIX4R { VEC4 right, up, forward, pos; } MATRIX4R;
typedef struct BoatSpray { int emitters; } BoatSpray;

typedef struct TorpedoState {
    Moby *target;                   /* 0x00 */
    Moby *owner;                    /* 0x04 */
    float turnSpeed;                /* 0x08 */
    BoatSpray spray;                /* 0x0C */
    char trail[0x20];               /* 0x10 */
    unsigned int sound;             /* 0x30 */
} TorpedoState;

typedef struct SOUND_ASSET_HANDLE { unsigned int word_00, word_04; } SOUND_ASSET_HANDLE;
typedef struct SplashParams SplashParams;
extern SOUND_ASSET_HANDLE g_l06rSoundHandle[];
extern const SplashParams D_L17_0022F270;
extern const VEC3 D_L17_0022F250;
extern const char D_L17_001FA128[];
extern const char D_L17_0022D5D8[];

/* "ht_bullseye" */
extern int VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(VEC3 *out, const VEC3 *pos, int *section, Moby **moby);

extern int GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(const VEC3 *pos, float radius, float damage, Moby *moby, unsigned int damageId, unsigned int damageFlags, unsigned int damageAmount, int type, int strength, unsigned int extra);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void Splash_Create__FPC4VEC3PC12SplashParamsi(const VEC3 *pos, const SplashParams *params, int count);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(VEC3 *up, VEC3 *left, const VEC3 *forward, const VEC3 *upHint, const VEC3 *fallback);
extern void BoatSpray_Update__FP9BoatSprayPC7MATRIX4PC4VEC3fT2PC15BoatSprayConfig(BoatSpray *spray, const MATRIX4R *matrix, const VEC3 *velocity, float speed, const VEC3 *offset, const void *config);

/* Finds the collision position of a point of the track and the section it lies in. */
static __inline__ void FindSection(const VEC3 *position, VEC3 *out, int *section)
{
    VehicleSection_GetCollisionPos__FP4VEC3PC4VEC3PiPP4Moby(out, position, section, 0);
}

static __inline__ const SOUND_ASSET_HANDLE *GetSound(const SOUND_ASSET_HANDLE *sounds, int index)
{
    return &sounds[index];
}

static __inline__ const VEC3 *CopyDirection(VEC3 *out, const VEC3 *in)
{
    Vec3Copy(out, in);
    return out;
}

static __inline__ void LookAlong(MATRIX4R *m, const VEC3 *forward, const VEC3 *up, const VEC3 *side)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22((VEC3 *)&m->right, (VEC3 *)&m->up, forward, up, side);
}

static __inline__ void SetForwardAndPos(MATRIX4R *m, const VEC3 *forward, const VEC3 *pos)
{
    Vec3Copy((VEC3 *)&m->forward, forward);
    Vec3Copy((VEC3 *)&m->pos, pos);
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

void ClankVehicleTorpedo_Detonate__FP4Moby(Moby *self)
{
    TorpedoState *state = self->vars;
    VEC3 pos;
    MATRIX4R matrix;
    int section;
    const VEC3 *forward;

    FindSection(&self->mat.pos, &pos, &section);
    if (GU_DamageInSphere__FPC4VEC3ffP4MobyUiUiUi14MobyDamageType18MobyDamageStrengthUi(&pos, 3.0f, 2.0f, state->owner, 0x29, 1, 0x2E3E, 0, 2, (1 << section) & 1))
        HUDHELP_showHelp__FPCciUibT3(D_L17_0022D5D8, -402, 0xFFFFFFFF, 0, 0);
    MOBY_StopSound__FUi(state->sound);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(GetSound(g_l06rSoundHandle, 27), &self->mat.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    Splash_Create__FPC4VEC3PC12SplashParamsi(&self->mat.pos, &D_L17_0022F270, 5);
    forward = CopyDirection((VEC3 *)&matrix.forward, &self->mat.at);
    LookAlong(&matrix, forward, &self->mat.up, &self->mat.left);
    SetForwardAndPos(&matrix, forward, &self->mat.pos);
    BoatSpray_Update__FP9BoatSprayPC7MATRIX4PC4VEC3fT2PC15BoatSprayConfig(&state->spray, &matrix, &self->mat.at, 60.0f * 0.44704f * (1.0f / 25.0f), &D_L17_0022F250, D_L17_001FA128);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(GetSound(g_l06rSoundHandle, 22), &self->mat.pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
