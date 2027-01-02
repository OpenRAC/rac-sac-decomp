/* RATCHET_ChangeStates__FP7RATCHET -- 7268 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Leaves the current state of the player and enters the requested one:
 * starts its animation and sound and sets up its speed, timers and flags.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct MATRIX3 {
    float m[3][4];
} MATRIX3;

typedef struct SPRING_V4 {
    VEC4 value;
    VEC4 goal;
    VEC4 velocity;
    float field_30;
    float field_34;
    float field_38;
} SPRING_V4;

typedef struct EasedValue {
    float value;
    float goal;
    float velocity;
} EasedValue;

typedef struct Sub {
    char pad_00[0x10];
    float animSpeed; /* 0x10 */
} Sub;

typedef struct Moby {
    char pad_00[0x10];
    VEC4 forward; /* 0x10 */
    char pad_20[0x10];
    VEC3 pos; /* 0x30 */
    char pad_3C[0xC];
    Sub *sub; /* 0x48 */
    char pad_4C[0x18];
    unsigned int flags; /* 0x64 */
    char pad_68[8];
    int target; /* 0x70 */
} Moby;

typedef struct RATCHET {
    char pad_000[0x30];
    VEC3 pos; /* 0x30 */
    char pad_03C[0x70];
    VEC3 speed; /* 0xAC */
    char pad_0B8[4];
    SPRING_V4 forward;    /* 0xBC */
    SPRING_V4 rotation;   /* 0xF8 */
    EasedValue moveSpeed; /* 0x134 */
    char pad_140[0x94];
    EasedValue easedHeight; /* 0x1D4 */
    char pad_1E0[0x4C];
    Moby *ground; /* 0x22C */
    char pad_230[0x30];
    Moby *moby; /* 0x260 */
    union {
        unsigned int all;
        struct {
            unsigned int field_0 : 13;
            unsigned int field_13 : 1;
            unsigned int field_14 : 10;
            unsigned int field_24 : 1;
            unsigned int field_25 : 7;
        } bits;
    } abilities; /* 0x264 */
    char pad_268[8];
    unsigned int field_270_0 : 1;
    unsigned int field_270_1 : 31;
    char pad_274[0x3C];
    float field_2B0; /* 0x2B0 */
    float field_2B4; /* 0x2B4 */
    char pad_2B8[0x8C];
    int weaponState; /* 0x344 */
    char pad_348[0x29];
    unsigned char gadgetInHand; /* 0x371 */
    unsigned char field_372;    /* 0x372 */
    char pad_373[0x41];
    Moby *weapon;    /* 0x3B4 */
    Moby *field_3B8; /* 0x3B8 */
    int anim;        /* 0x3BC */
    char pad_3C0[0x36];
    unsigned char field_3F6; /* 0x3F6 */
    char pad_3F7[0x17D];
    void *gadgets; /* 0x574 */
    char pad_578[0x53C];
    short state;     /* 0xAB4 */
    short nextState; /* 0xAB6 */
    char pad_AB8[2];
    short field_ABA; /* 0xABA */
    float field_ABC; /* 0xABC */
    float field_AC0; /* 0xAC0 */
    float field_AC4; /* 0xAC4 */
    float field_AC8; /* 0xAC8 */
    float gravity;   /* 0xACC */
    float field_AD0; /* 0xAD0 */
    float field_AD4; /* 0xAD4 */
    float field_AD8; /* 0xAD8 */
    float field_ADC; /* 0xADC */
    char pad_AE0[4];
    float field_AE4;   /* 0xAE4 */
    float field_AE8;   /* 0xAE8 */
    float field_AEC;   /* 0xAEC */
    float field_AF0;   /* 0xAF0 */
    VEC3 groundNormal; /* 0xAF4 */
    char pad_B00[8];
    int field_B08;   /* 0xB08 */
    float field_B0C; /* 0xB0C */
    float field_B10; /* 0xB10 */
    char pad_B14[0x7C];
    Moby *field_B90; /* 0xB90 */
    Moby *heliPack;  /* 0xB94 */
    char pad_B98[4];
    float field_B9C; /* 0xB9C */
    char pad_BA0[0x40];
    VEC3 deathPos; /* 0xBE0 */
} __attribute__((aligned(16))) RATCHET;

/* Tuning values and sounds live in one-field holders. */
typedef struct FloatRef {
    float value;
} FloatRef;

typedef struct SoundRef {
    void *sound;
} SoundRef;

extern int rand(void);
extern float sqrtf(float x);
extern void RATCHET_ExitState__FP7RATCHET(RATCHET *self);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *m, unsigned int anim, float t);
extern void MOBY_SetMobyAnimSpeed__FP4Mobyf(Moby *m, float speed);
extern void MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(
    Moby *m, void *snd, void *p, int a, int b, int c, int d, int e);
extern void PLAYER_SetForwardSpring__FP6PLAYERfff(RATCHET *self, float x, float y, float z);
extern void PLAYER_ShowPlayerWeapon__FP6PLAYERb(RATCHET *self, int show);
extern void PLAYER_SetUserCam__Fb(int on);
extern int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
    RATCHET *self, float *height, float range, float offset, float *water, int *status, VEC3 *normal);
extern void GU_CopySpring_V4__FP9SPRING_V4T0b(SPRING_V4 *dst, SPRING_V4 *src, int copyAll);
extern void WrenchShared_PlaySwingSound__FP4Moby(Moby *m);
extern void Helipack_Expand__FP4Moby(Moby *m);
extern void Helipack_Contract__FP4Moby(Moby *m);
extern void RATCHET_ShowHeliPack__Fb(int show);
extern void BOLTCRANK_Start__FP7RATCHET(RATCHET *self);
extern void LEDGEGRAB_Start__FP7RATCHET(RATCHET *self);
extern void ZIPLINE_Start__FP7RATCHET(RATCHET *self);
extern void GRINDRAIL_Start__FP7RATCHET(RATCHET *self);
extern void SLIDE_Start__FP7RATCHET(RATCHET *self);
extern void SWIM_Start__FP7RATCHETf(RATCHET *self, float depth);
extern void MAGNABOOTS_Start__FP7RATCHET(RATCHET *self);
extern Moby *Hypershot_GetTarget__FP4Moby(Moby *m);
extern void HOOKSHOT_Start__FP7RATCHETP4Moby(RATCHET *self, Moby *target);
extern void FIRSTPERSON_Start__FP6PLAYERPC7MATRIX3ff(RATCHET *self, const MATRIX3 *m, float rad, float yOfs);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC3 *p, int flag, float f, void *inst);
extern void *CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *pos, float *target, int id, void *ctx);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern const MATRIX3 g_identityMatrix3;
extern VEC3 G_ZeroVector;
extern MATRIX4 D_L03_003DD848;
extern MATRIX4 D_L03_003DD808;
extern int D_L03_003DD888;
extern SoundRef G_pPlayerJumpSound;
extern SoundRef G_pPlayerDoubleJumpSound;
extern SoundRef G_pPlayerLandSound;
extern SoundRef G_pPlayerDeathFallSound;
extern unsigned char g_bRenderPlayerShadow;
extern FloatRef g_ratchet_walloper_windup_start_frame;
extern FloatRef g_ratchet_walloper_windup_anim_speed;
extern const float g_plr_coll_sphr_rad;
extern const float g_plr_coll_sphr_y_ofs;
extern const float g_plr_line_coll_y_ofs;
extern FloatRef D_L03_00295F74;
extern FloatRef D_L03_0029608C;
extern FloatRef D_L03_00296090;
extern FloatRef D_L03_00296094;
extern FloatRef D_L03_00296098;
extern FloatRef D_L03_0029609C;

#define SET_ANIM(self, id, blend, start) \
    ((self)->anim = (id), MOBY_BlendMobyAnim__FP4MobyUifbT3f((self)->moby, (id), (blend), 0, 1, (start)))

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return rand() * 4.65661287e-10f * range + lo;
}

static __inline__ void PlaySound(RATCHET *self, void *snd)
{
    MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(self->moby, snd, 0, 0, 0, 0, 0, 0);
}

static __inline__ MATRIX4 *CamMatrix(void)
{
    if (g_cam_HasBeenUpdated)
        return &g_cam_worldMat;
    return 0;
}

static __inline__ void Copy3(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Clear3(VEC3 *v)
{
    v->z = v->y = v->x = 0.0f;
}

static __inline__ void Negate3(VEC3 *d, const VEC3 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static __inline__ void AddScaled(VEC3 *d, const VEC3 *a, const VEC3 *b, float s)
{
    d->x = a->x + b->x * s;
    d->y = a->y + b->y * s;
    d->z = a->z + b->z * s;
}

static __inline__ void CopyMatrix(MATRIX4 *d, const MATRIX4 *s)
{
    d->m[2][0] = s->m[2][0];
    d->m[2][1] = s->m[2][1];
    d->m[2][2] = s->m[2][2];
    d->m[2][3] = s->m[2][3];
    d->m[0][0] = s->m[0][0];
    d->m[0][1] = s->m[0][1];
    d->m[0][2] = s->m[0][2];
    d->m[0][3] = s->m[0][3];
    d->m[1][0] = s->m[1][0];
    d->m[1][1] = s->m[1][1];
    d->m[1][2] = s->m[1][2];
    d->m[1][3] = s->m[1][3];
    d->m[3][0] = s->m[3][0];
    d->m[3][1] = s->m[3][1];
    d->m[3][2] = s->m[3][2];
    d->m[3][3] = s->m[3][3];
}

static __inline__ int NormalizeTo(VEC3 *out, const VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (len2 < 9.53674316e-07f)
        return 0;
    len = sqrtf(len2);
    inv = 1.0f / len;
    out->x = inv * v->x;
    out->y = inv * v->y;
    out->z = inv * v->z;
    return 1;
}

static __inline__ int Normalize(VEC3 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (len2 < 9.53674316e-07f)
        return 0;
    len = sqrtf(len2);
    inv = 1.0f / len;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return 1;
}

static __inline__ int IsWeaponState(RATCHET *self, int state)
{
    return self->weaponState == state;
}

/* One-byte truth value. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsSwinging(RATCHET *self)
{
    Bool result;

    result.value = self->weapon != 0 && self->gadgetInHand != 0 && IsWeaponState(self, 1);
    return result;
}

static __inline__ void MoveAway(Moby *m)
{
    if (m != 0)
        m->pos.y += 10000.0f;
}

static __inline__ void Hide(Moby *m)
{
    if (m != 0)
        m->flags |= 8;
}

static __inline__ int HasAbility(RATCHET *self, int n)
{
    return (self->abilities.all >> n) & 1;
}

static __inline__ void ExpandHeliPack(RATCHET *self)
{
    if (self->heliPack != 0)
        Helipack_Expand__FP4Moby(self->heliPack);
}

static __inline__ void ContractHeliPack(RATCHET *self)
{
    if (self->heliPack != 0)
        Helipack_Contract__FP4Moby(self->heliPack);
}

/* Holds the camera where it is now. */
static __inline__ void FreezeCamera(void)
{
    const MATRIX4 *cam;

    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
        0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, &D_L03_003DD848);
    if (CamMatrix() != 0)
        cam = CamMatrix();
    else
        cam = &g_identityMatrix;
    CopyMatrix(&D_L03_003DD848, cam);
    D_L03_003DD808 = D_L03_003DD848;
    D_L03_003DD888 = 0;
    PLAYER_SetUserCam__Fb(1);
}

void RATCHET_ChangeStates__FP7RATCHET(RATCHET *self)
{
    VEC3 v;

    if (self->nextState != -1 && self->nextState != self->state)
        RATCHET_ExitState__FP7RATCHET(self);
    if (self->state >= 35 && self->state <= 43)
        return;

    switch (self->nextState) {
    case -1:
        return;
    case 0:
        self->field_2B0 = 720.0f * (1.0f / 25.0f);
        self->field_2B4 = RandRange(300.0f * (1.0f / 25.0f), 720.0f * (1.0f / 25.0f));
        self->speed.y = 0.0f;
        break;
    case 21:
        SET_ANIM(self, 0x1A, 0.05f, 0.0f);
        self->speed.y = 0.0f;
        break;
    case 55:
        SET_ANIM(self, 0x4C, 0.05f, 0.0f);
        self->speed.y = 0.0f;
        break;
    case 49:
        SET_ANIM(self, 0x48, 0.05f, 0.0f);
        self->speed.y = 0.0f;
        break;
    case 65:
        SET_ANIM(self, 0x64, 0.05f, g_ratchet_walloper_windup_start_frame.value);
        MOBY_SetMobyAnimSpeed__FP4Mobyf(self->moby, g_ratchet_walloper_windup_anim_speed.value);
        self->speed.y = 0.0f;
        break;
    case 2:
        self->speed.y = 0.0f;
        break;
    case 66:
        SET_ANIM(self, 0x65, 0.05f, 0.0f);
        self->speed.y = 0.0f;
        break;
    case 67:
        SET_ANIM(self, 0x66, 0.05f, 0.0f);
        self->speed.y = 0.0f;
        break;
    case 71:
        self->field_270_0 = 0;
        SET_ANIM(self, 0x6A, 0.05f, 0.0f);
        self->moby->sub->animSpeed = 1.5f;
        self->speed.y = 0.0f;
        break;
    case 72:
        self->field_270_0 = 0;
        SET_ANIM(self, 0x6B, 0.05f, 0.0f);
        self->moby->sub->animSpeed = 1.0f;
        self->speed.y = 0.0f;
        break;
    case 73:
        self->field_270_0 = 0;
        SET_ANIM(self, 0x6C, 0.05f, 0.0f);
        self->moby->sub->animSpeed = 1.0f;
        self->speed.y = 0.0f;
        break;
    case 28:
        SET_ANIM(self, 0x27, 0.2f, 0.0f);
        self->moby->sub->animSpeed = 2.0f;
        self->speed.y = 0.0f;
        break;
    case 61:
        SET_ANIM(self, 0x5A, 0.05f, 0.0f);
        self->speed.y = 0.0f;
        break;
    case 62: {
        if (HasAbility(self, 20)) {
            MATRIX4 *cam = CamMatrix();
            unsigned char ok;

            v.x = cam->m[2][0];
            v.y = 0.0f;
            v.z = cam->m[2][2];
            ok = NormalizeTo((VEC3 *)&self->rotation.goal, &v);
            if (ok)
                PLAYER_SetForwardSpring__FP6PLAYERfff(self, 0.5f, 0.3f, 10000.0f);
            self->field_3F6 = 0;
        }
        SET_ANIM(self, 0x5C, 0.05f, 0.0f);
        self->speed.y = 0.0f;
        break;
    }
    case 45:
        Negate3((VEC3 *)&self->forward.value, (VEC3 *)CamMatrix()->m[2]);
        self->forward.value.y = 0.0f;
        Normalize((VEC3 *)&self->forward.value);
        Copy3((VEC3 *)&self->forward.goal, (VEC3 *)&self->forward.value);
        Copy3((VEC3 *)&self->forward.velocity, &G_ZeroVector);
        self->speed.y = 0.0f;
        break;
    case 46:
        PlaySound(self, G_pPlayerDoubleJumpSound.sound);
        self->field_AE8 = 0.0f;
        self->field_AD4 = 0.0f;
        self->field_B08 = 1;
        self->gravity = -0.012f;
        self->speed.y = 0.163555562f;
        self->field_AD8 = 15.0f;
        SET_ANIM(self, 0x41, 0.1f, self->field_AE8);
        GU_CopySpring_V4__FP9SPRING_V4T0b(&self->forward, &self->rotation, 0);
        break;
    case 3:
        self->abilities.bits.field_13 = 1;
        PlaySound(self, G_pPlayerJumpSound.sound);
        self->field_AD4 = 15.0f;
        self->gravity = -0.012f;
        self->field_AE8 = 5.0f;
        self->field_B08 = 1;
        self->speed.y = self->field_ABC;
        self->field_AD8 = 15.0f;
        self->field_ADC = 1.0f;
        SET_ANIM(self, 4, 0.2f, 0.0f);
        GU_CopySpring_V4__FP9SPRING_V4T0b(&self->forward, &self->rotation, 0);
        break;
    case 47: {
        float start;

        self->field_AEC = 0.0f;
        start = self->field_AEC;
        SET_ANIM(self, 5, 0.2f, start);
        self->groundNormal.y = start;
        Normalize(&self->groundNormal);
        break;
    }
    case 57:
        SET_ANIM(self, 5, 0.2f, 0.0f);
        break;
    case 4:
        self->field_AEC = 5.0f;
        /* fall through */
    case 27:
        self->nextState = 4;
        SET_ANIM(self, 5, 0.2f, 0.0f);
        break;
    case 5:
        self->speed.y = 0.0f;
        self->field_B08 = 0;
        PlaySound(self, G_pPlayerLandSound.sound);
        SET_ANIM(self, 6, 0.1f, 0.0f);
        if (self->field_B90 != 0)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->field_B90, 0, 0.2f, 0, 1, 0.0f);
        ContractHeliPack(self);
        break;
    case 6:
        self->abilities.bits.field_13 = 0;
        PlaySound(self, G_pPlayerDoubleJumpSound.sound);
        self->field_AD4 = 0.0f;
        self->field_AEC = 12.0f;
        self->field_B08 = 1;
        self->speed.y = self->field_AC0;
        SET_ANIM(self, 7, 0.1f, self->field_AD4);
        self->field_AE4 = 0.008f;
        break;
    case 51:
        PLAYER_ShowPlayerWeapon__FP6PLAYERb(self, 0);
        self->abilities.bits.field_13 = 1;
        PlaySound(self, G_pPlayerDoubleJumpSound.sound);
        self->field_AD4 = 0.0f;
        self->gravity = -0.012f;
        self->field_B08 = 1;
        self->speed.y = 0.16f;
        self->field_AEC = 12.0f;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x38, 0.1f, 0, 1, self->field_AD4);
        self->field_AE4 = 0.008f;
        break;
    case 14:
        self->field_B08 = 1;
        self->gravity = -0.08f;
        PLAYER_ShowPlayerWeapon__FP6PLAYERb(self, 1);
        self->field_AD8 = 0.0f;
        self->speed.y = (1.5f - self->gravity * 0.5f * 14.0f * 14.0f) / 14.0f;
        SET_ANIM(self, 0xA, 0.2f, self->field_AD8);
        ContractHeliPack(self);
        break;
    case 16:
        self->field_AD4 = 0.0f;
        if (self->weapon != 0) {
            WrenchShared_PlaySwingSound__FP4Moby(self->weapon);
            MOBY_SnapMobyAnim__FP4MobyUif(self->weapon, 2, 0.0f);
            self->weapon->sub->animSpeed = 0.92f;
        }
        break;
    case 17:
        self->speed.y = 0.0f;
        self->field_AF0 = 7.0f * (1.0f / 25.0f);
        self->field_B08 = 0;
        break;
    case 68:
        self->field_B08 = 1;
        self->gravity = -0.012f;
        PLAYER_ShowPlayerWeapon__FP6PLAYERb(self, 1);
        self->field_AD8 = 0.0f;
        self->speed.y = (1.5f - self->gravity * 0.5f * 14.0f * 14.0f) / 14.0f;
        SET_ANIM(self, 0x67, 0.2f, self->field_AD8);
        ContractHeliPack(self);
        break;
    case 69:
        self->field_AD4 = 0.0f;
        SET_ANIM(self, 0x68, 0.2f, 0.0f);
        break;
    case 70:
        self->speed.y = 0.0f;
        self->field_AF0 = 7.0f * (1.0f / 25.0f);
        self->field_B08 = 0;
        SET_ANIM(self, 0x69, 0.02f, self->speed.y);
        break;
    case 74:
        self->field_B08 = 1;
        self->gravity = -0.012f;
        PLAYER_ShowPlayerWeapon__FP6PLAYERb(self, 1);
        self->field_AD8 = 0.0f;
        self->speed.y = (1.5f - self->gravity * 0.5f * 14.0f * 14.0f) / 14.0f;
        SET_ANIM(self, 0x6D, 0.2f, self->field_AD8);
        ContractHeliPack(self);
        break;
    case 75:
        self->field_AD4 = 0.0f;
        SET_ANIM(self, 0x6E, 0.2f, 0.0f);
        break;
    case 76:
        self->speed.y = 0.0f;
        self->field_AF0 = 7.0f * (1.0f / 25.0f);
        self->field_B08 = 0;
        SET_ANIM(self, 0x6F, 0.02f, self->speed.y);
        break;
    case 13:
        self->abilities.bits.field_13 = 0;
        SET_ANIM(self, 0xB, 0.1f, 0.0f);
        if (self->field_B90 != 0)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->field_B90, 1, 0.2f, 0, 1, 0.0f);
        ExpandHeliPack(self);
        break;
    case 7:
        self->abilities.bits.field_13 = 0;
        self->speed.y = self->field_AC4;
        self->moveSpeed.value = self->moveSpeed.goal = self->moveSpeed.velocity = 0.0f;
        self->field_B08 = 1;
        SET_ANIM(self, 8, 0.125f, 0.3f);
        self->gravity = -0.0126754185f;
        self->speed.y = 0.297872335f;
        ExpandHeliPack(self);
        break;
    case 12:
        self->abilities.bits.field_13 = 0;
        self->field_B08 = 1;
        self->speed.y = self->field_AC8;
        SET_ANIM(self, 9, 0.125f, 0.233333334f);
        self->speed.y = -(self->field_AD0 * 20.0f);
        D_L03_00295F74.value = 0.225f;
        ExpandHeliPack(self);
        break;
    case 8:
        self->abilities.bits.field_13 = 0;
        self->speed.y = self->field_AC8;
        self->field_B08 = 1;
        self->field_AD4 = 0.0f;
        break;
    case 32:
        SET_ANIM(self, 0x37, 0.1f, 0.4f);
        self->moby->sub->animSpeed = 2.3f;
        self->speed.y = 0.0f;
        break;
    case 9: {
        self->abilities.bits.field_24 = 0;
        if (IsSwinging(self).value)
            WrenchShared_PlaySwingSound__FP4Moby(self->weapon);
        SET_ANIM(self, 0xC, 0.1f, 0.4f);
        self->moby->sub->animSpeed = 1.6f;
        self->speed.y = 0.0f;
        break;
    }
    case 10:
        self->abilities.bits.field_24 = 0;
        WrenchShared_PlaySwingSound__FP4Moby(self->weapon);
        SET_ANIM(self, 0xD, 0.15f, 0.0f);
        self->moby->sub->animSpeed = 1.6f;
        self->speed.y = 0.0f;
        self->field_372 = 0;
        break;
    case 11:
        self->abilities.bits.field_24 = 0;
        WrenchShared_PlaySwingSound__FP4Moby(self->weapon);
        SET_ANIM(self, 0xE, 0.15f, 0.0f);
        self->moby->sub->animSpeed = 1.6f;
        self->speed.y = 0.0f;
        self->field_372 = 0;
        break;
    case 18:
        SET_ANIM(self, 0x12, 0.15f, 0.0f);
        self->moby->sub->animSpeed = 2.2f;
        self->speed.y = 0.0f;
        break;
    case 19:
        self->abilities.bits.field_13 = 0;
        self->field_B08 = 1;
        self->speed.y = 0.15f;
        SET_ANIM(self, 0x13, 0.15f, 0.0f);
        break;
    case 20:
        if (self->weapon != 0)
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->weapon, 3, 0.3f, 0, 1, 0.0f);
        BOLTCRANK_Start__FP7RATCHET(self);
        self->speed.y = 0.0f;
        break;
    case 22:
        LEDGEGRAB_Start__FP7RATCHET(self);
        ContractHeliPack(self);
        self->speed.y = 0.0f;
        break;
    case 23:
        ZIPLINE_Start__FP7RATCHET(self);
        break;
    case 48:
        self->speed.y = 0.0f;
        GRINDRAIL_Start__FP7RATCHET(self);
        break;
    case 24:
        SLIDE_Start__FP7RATCHET(self);
        break;
    case 26:
        SWIM_Start__FP7RATCHETf(self, -0.3f);
        self->nextState = 25;
        break;
    case 25:
        SWIM_Start__FP7RATCHETf(self, -0.05f);
        g_bRenderPlayerShadow = 0;
        break;
    case 35:
        Hide(self->moby);
        self->gadgets = 0;
        Copy3(&self->deathPos, &self->pos);
        if (self->moby != 0) {
            AddScaled(&v, &self->pos, (VEC3 *)&self->moby->forward, 1.0f);
            CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&v, 0, 0.0f, 0);
            if (self->moby != 0)
                self->moby->flags |= 0x20;
        }
        MoveAway(self->weapon);
        MoveAway(self->field_3B8);
        MoveAway(self->field_B90);
        MoveAway(self->heliPack);
        self->field_B9C = 150.0f;
        MOBY_SnapMobyAnim__FP4MobyUif(self->moby, 0, 0.0f);
        break;
    case 29:
        self->speed.y = 0.0f;
        MAGNABOOTS_Start__FP7RATCHET(self);
        break;
    case 33:
        self->speed.y = 0.0f;
        HOOKSHOT_Start__FP7RATCHETP4Moby(self, Hypershot_GetTarget__FP4Moby(self->weapon));
        break;
    case 31:
        self->speed.y = 0.0f;
        FIRSTPERSON_Start__FP6PLAYERPC7MATRIX3ff(self, &g_identityMatrix3, g_plr_coll_sphr_rad, g_plr_coll_sphr_y_ofs);
        break;
    case 36:
        self->speed.y = 0.0f;
        SET_ANIM(self, 0x3E, 0.125f, self->speed.y);
        Copy3(&self->deathPos, &self->pos);
        Hide(self->moby);
        break;
    case 38:
    case 39:
        FreezeCamera();
        self->moby->target = 0;
        SET_ANIM(self, 5, 0.125f, 0.0f);
        Copy3(&self->deathPos, &self->pos);
        PlaySound(self, G_pPlayerDeathFallSound.sound);
        ContractHeliPack(self);
        Hide(self->moby);
        break;
    case 37:
        SET_ANIM(self, 0x3D, 0.125f, 0.0f);
        Copy3(&self->deathPos, &self->pos);
        Hide(self->moby);
        break;
    case 40:
        FreezeCamera();
        self->moby->target = 0;
        SET_ANIM(self, 0x3F, 0.125f, 0.0f);
        Copy3(&self->deathPos, &self->pos);
        Hide(self->moby);
        break;
    case 42:
        FreezeCamera();
        self->moby->flags &= ~0x200000;
        SET_ANIM(self, 0, 0.125f, 0.0f);
        Copy3(&self->deathPos, &self->pos);
        Hide(self->moby);
        break;
    case 52:
        self->field_B08 = 2;
        SET_ANIM(self, 0x4D, 0.5f, 0.0f);
        self->field_AE4 = 0.5f;
        RATCHET_ShowHeliPack__Fb(0);
        self->easedHeight.value = 0.0f;
        self->easedHeight.velocity = 0.0f;
        self->field_ABA = 0;
        Clear3(&self->speed);
        break;
    case 53:
        SET_ANIM(self, 5, 0.5f, 0.0f);
        break;
    case 54:
        SET_ANIM(self, 0x4E, 0.2f, 0.0f);
        break;
    case 58:
        SET_ANIM(self, 0x3D, 0.15f, 0.0f);
        break;
    case 59:
        ContractHeliPack(self);
        break;
    case 60:
        self->speed.y = 0.0f;
        SET_ANIM(self, 0x52, 0.15f, 0.0f);
        break;
    case 43: {
        float height;
        float water;
        int status;
        unsigned char missed;

        SET_ANIM(self, 0x52, 0.125f, 0.0f);
        Copy3(&self->deathPos, &self->pos);
        self->field_B9C = 0.0f;
        self->easedHeight.value = self->pos.y;
        height = 0.0f;
        water = 0.0f;
        missed = PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
                     self, &height, 10.0f, g_plr_line_coll_y_ofs, &water, &status, &self->groundNormal) != 1;
        if (missed)
            self->easedHeight.goal = height;
        else
            self->easedHeight.goal = self->pos.y;
        break;
    }
    case 63: {
        float time;
        float accel;

        self->abilities.bits.field_13 = 0;
        self->field_B08 = 1;
        self->speed.y = self->field_AC4;
        self->moveSpeed.value = self->moveSpeed.goal = self->moveSpeed.velocity = 0.0f;
        SET_ANIM(self, 8, D_L03_0029609C.value, 0.3f);
        time = D_L03_00296098.value;
        self->field_B10 = D_L03_0029608C.value * (1.0f / 25.0f);
        accel = -D_L03_00296090.value / (time * time);
        self->speed.y = -(accel * time);
        self->gravity = accel * D_L03_00296094.value;
        self->field_B0C = 0.0f;
        ExpandHeliPack(self);
        break;
    }
    case 56:
        self->abilities.bits.field_13 = 0;
        self->field_AD4 = 15.0f;
        self->field_AD8 = 15.0f;
        self->gravity = -6.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
        PlaySound(self, G_pPlayerJumpSound.sound);
        self->field_B08 = 1;
        SET_ANIM(self, 4, 0.2f, 0.0f);
        GU_CopySpring_V4__FP9SPRING_V4T0b(&self->forward, &self->rotation, 0);
        self->ground = 0;
        break;
    }
    self->state = self->nextState;
    self->nextState = -1;
}
