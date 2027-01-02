/* CuffLinkWeapon_Update__FP4Mobyf -- 1060 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Aims the cuff link launcher, draws its reticle and throws a bomb when the
 * fire button is pressed and there is ammunition left.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;
    VEC3 up;                    /* +0x10 */
    float unk_1C;
    VEC3 fwd;                   /* +0x20 */
    float unk_2C;
    VEC4 pos;                   /* +0x30 */
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category;     /* +0x4B */
} MobyType;

typedef struct Moby {
    VEC4 right;
    VEC3 up;                    /* +0x10 */
    float unk_1C;
    VEC4 fwd;                   /* +0x20 */
    VEC3 pos;                   /* +0x30 */
    float unk_3C;
    MobyType *type;             /* +0x40 */
    unsigned char form;
    unsigned char mode;         /* +0x45 */
    char pad_46[0x12];
    void *state;                /* +0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x264];
    unsigned int abilities;     /* +0x264 */
} PLAYER;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altControls; /* +0x42 */
} GlobalVars;

typedef struct Reticle {
    char pad_00[0x24];
    unsigned char locked;       /* +0x24 */
    char pad_25[0x2B];
} Reticle;

typedef struct CuffLinkWeaponState {
    PLAYER *player;             /* +0x00 */
    Moby *target;               /* +0x04 */
    Reticle reticle;            /* +0x08 */
    VEC3 targetPos;             /* +0x58 */
    int cooldown;               /* +0x64 */
    unsigned char canFire;      /* +0x68 */
} CuffLinkWeaponState;

typedef struct GadgetData {
    char pad_00[0x60];
    int ammo;                   /* +0x60 */
} GadgetData;

typedef struct AutoAimConfig AutoAimConfig;
typedef struct GloveConfig GloveConfig;
typedef struct SoundHandle SoundHandle;
struct AutoAimConfig { int unk_00[4]; };
struct GloveConfig { int unk_00[4]; };
struct SoundHandle { int unk_00[4]; };

extern const AutoAimConfig D_L01_002ABB40;
extern unsigned char D_L01_0026B6F8;
extern const float g_reticle_defaultNormalOffset;
extern const GloveConfig G_cuffLinkBombConfig;
extern const SoundHandle D_L01_003ACD40;
extern const char D_L01_002A7360[];
extern const VEC3 g_zeroVec3;
extern const MATRIX4 g_identityMatrix;
extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;

extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern Moby *Glove_AutoAim__FP6PLAYERP4VEC3T1PC4VEC3fbPC20PLAYER_AutoAimConfig(PLAYER *player, VEC3 *pos, VEC3 *normal, const VEC3 *origin, float range, int firstPerson, const AutoAimConfig *config);
extern Moby *GadgetTarget_GetClosestOnScreen__FPC4VEC3fUiPb(const VEC3 *origin, float range, unsigned int gadget, unsigned char *priority);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *reticle, int locked, void *target, int type);
extern void Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(Reticle *reticle, const VEC3 *pos, const VEC3 *normal, float offset, unsigned int flags);
extern void CLANK_RegisterInterestingObject__FP5CLANKP4MobyibPC4VEC3(void *clank, Moby *moby, int priority, int flag, const VEC3 *offset);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern int Glove_DrawReticleFirstPerson__FP4MobyPC7MATRIX4P4VEC3P7ReticlePC11GloveConfigUi(Moby *moby, const MATRIX4 *aim, VEC3 *pos, Reticle *reticle, const GloveConfig *config, unsigned int flags);
extern int Glove_DrawReticleRegular__FP4MobyPC4VEC3P4VEC3P7ReticlePC11GloveConfigUi(Moby *moby, const VEC3 *dir, VEC3 *pos, Reticle *reticle, const GloveConfig *config, unsigned int flags);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(const PLAYER *player);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void CuffLinkBomb_Fire__FP4MobyPC4VEC3T1bT0(Moby *bomb, const VEC3 *from, const VEC3 *to, int unlocked, Moby *target);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern int rand(void);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

static __inline__ void Vec3_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Vec3_Scale(VEC3 *out, const VEC3 *in, float scale)
{
    out->x = in->x * scale;
    out->y = in->y * scale;
    out->z = in->z * scale;
}

static __inline__ void Vec3_AddScaled(VEC3 *out, const VEC3 *in, float scale)
{
    out->x += in->x * scale;
    out->y += in->y * scale;
    out->z += in->z * scale;
}

static __inline__ void CuffLinkWeapon_Fire(Moby *moby, Moby *target)
{
    CuffLinkWeaponState *state = moby->state;
    Moby *bomb = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x29E37190, 0x29E37190, &g_identityMatrix, 0);

    if (bomb != 0) {
        GadgetData *data;

        CuffLinkBomb_Fire__FP4MobyPC4VEC3T1bT0(bomb, &moby->pos, &state->targetPos, !state->reticle.locked, state->target);
        data = GADGET_GetData__FUi(12);
        if (!HUDHELP_IsHelpShowing__Fv() && target != 0 && target->type->category == 1
            && rand() * (1.0f / 2147483648.0f) < 0.05f) {
            HUDHELP_showHelp__FPCciUibT3(D_L01_002A7360, -0x17E, 0xFFFFFFFF, 0, 0);
        }
        data->ammo--;
    }
    state->cooldown = 41;
}

void CuffLinkWeapon_Update__FP4Mobyf(Moby *moby, float dt)
{
    CuffLinkWeaponState *state = moby->state;
    PLAYER *player;
    Moby *target;
    int firstPerson;
    VEC3 normal;

    if (moby->mode == 0) {
        player = state->player;
        if (state->cooldown > 0) {
            state->cooldown--;
            return;
        }

        firstPerson = FIRSTPERSON_IsActive__FP6PLAYER(player);
        target = Glove_AutoAim__FP6PLAYERP4VEC3T1PC4VEC3fbPC20PLAYER_AutoAimConfig(player, &state->targetPos, &normal, &moby->pos, 15.0f, firstPerson, &D_L01_002ABB40);
        if (D_L01_0026B6F8) {
            unsigned char priority = 0;
            Moby *closest = GadgetTarget_GetClosestOnScreen__FPC4VEC3fUiPb(&moby->pos, 15.0f, 12, &priority);

            if (closest != 0 && (target == 0 || target->type->category == 5 || priority)) {
                target = closest;
                Vec3_Copy(&normal, &target->up);
                Vec3_Copy(&state->targetPos, &target->pos);
            }
        }

        if (target != 0) {
            state->target = target;
            state->canFire = 1;
            Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticle, 1, target, 1);
            Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(&state->reticle, &state->targetPos, &normal, g_reticle_defaultNormalOffset, 0);
            CLANK_RegisterInterestingObject__FP5CLANKP4MobyibPC4VEC3(g_pActivePlayer, target, 25, 1, &g_zeroVec3);
        } else {
            const MATRIX4 *aim;

            state->target = 0;
            Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticle, 0, 0, 1);
            aim = PLAYER_GetAimMatrix__FP6PLAYER(player);
            if (firstPerson) {
                state->canFire = Glove_DrawReticleFirstPerson__FP4MobyPC7MATRIX4P4VEC3P7ReticlePC11GloveConfigUi(moby, aim, &state->targetPos, &state->reticle, &G_cuffLinkBombConfig, 0);
            } else {
                VEC3 dir;

                Vec3_Scale(&dir, &aim->fwd, 0.866025388f);
                Vec3_AddScaled(&dir, &aim->up, 0.5f);
                state->canFire = Glove_DrawReticleRegular__FP4MobyPC4VEC3P4VEC3P7ReticlePC11GloveConfigUi(moby, &dir, &state->targetPos, &state->reticle, &G_cuffLinkBombConfig, 0);
            }
        }

        if ((player->abilities & 0x20) && state->canFire
            && ((CONTROLLER_GetButtonsPressed__FUi(2) & 0x40)
                || (pGV->altControls && (CONTROLLER_GetButtonsPressed__FUi(2) & 0x200)))) {
            if (WEAPON_GetCurrWeapAmmo__FPC6PLAYER(player) == 0) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003ACD40, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            } else {
                moby->mode = 14;
                CuffLinkWeapon_Fire(moby, target);
            }
        }
    }
}
