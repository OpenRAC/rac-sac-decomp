/* MineLauncher_Update__FP4Mobyf -- 924 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the mine launcher: loads a mine when there is ammo, removing the
 * oldest ones when too many are out, aims the reticle and fires on a press.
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

struct MobyType;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0x0C];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
    char pad_40[0x0C];
    unsigned short numActive;       /* 0x4C */
} MobyType;

typedef struct PLAYER {
    char pad_00[0x264];
    unsigned int abilities;         /* 0x264 */
} PLAYER;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct MineLauncherState {
    PLAYER *player;                 /* 0x00 */
    Moby *mine;                     /* 0x04 */
    Reticle reticle;                /* 0x08 */
    VEC3 target;                    /* 0x30 */
    int cooldown;                   /* 0x3C */
} MineLauncherState;

typedef struct GadgetData {
    char pad_00[0x60];
    int ammo;                       /* 0x60 */
} GadgetData;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short field_42;        /* 0x42 */
} GlobalVars;

struct SOUND_ASSET_HANDLE;
struct GloveConfig;

extern GlobalVars *pGV;
extern MobyType *D_L03_00295EA4;
extern struct SOUND_ASSET_HANDLE D_L03_003DA700;
extern const struct GloveConfig G_mineConfig;
extern const struct GloveConfig G_mineConfig_FP;

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void MineLauncher_PreDrawCallback__FP4Moby(Moby *moby);
extern int MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(Moby *moby,
    void (*callback)(Moby *), int stage);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
    int loop, int restart, float start);
extern float Mine_GetAgeInFrames__FP4Moby(Moby *moby);
extern void Mine_ForceExplode__FP4Moby(Moby *moby);
extern Moby *Mine_Spawn__FP4Moby(Moby *launcher);
extern void Mine_Fire__FP4MobyPC4VEC3T1(Moby *mine, const VEC4 *from, const VEC3 *target);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
    const struct SOUND_ASSET_HANDLE *sound, float volume, float pitch, int b, float distance,
    unsigned char c, int d);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *reticle, int locked,
    void *target, int type);
extern const MATRIX4 *PLAYER_GetAimMatrix__FP6PLAYER(PLAYER *player);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern int Glove_DrawReticleFirstPerson__FP4MobyPC7MATRIX4P4VEC3P7ReticlePC11GloveConfigUi(
    Moby *moby, const MATRIX4 *aim, VEC3 *target, Reticle *reticle,
    const struct GloveConfig *config, unsigned int flags);
extern int Glove_DrawReticleRegular__FP4MobyPC4VEC3P4VEC3P7ReticlePC11GloveConfigUi(
    Moby *moby, const VEC3 *direction, VEC3 *target, Reticle *reticle,
    const struct GloveConfig *config, unsigned int flags);

static __inline__ void Scale(VEC3 *out, const VEC4 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* Whether the fire button, or the second one when it is enabled, was pressed. */
#define IS_FIRE_PRESSED() \
    ((CONTROLLER_GetButtonsPressed__FUi(2) & 0x40) \
        || (pGV->field_42 && (CONTROLLER_GetButtonsPressed__FUi(2) & 0x200)))

void MineLauncher_Update__FP4Mobyf(Moby *self, float dt)
{
    MineLauncherState *state = self->state;
    GadgetData *data = GADGET_GetData__FUi(9);
    PLAYER *player;

    MOBY_RegisterPreDrawCallback__FP4MobyPFP4Moby_v15MobyRenderStage(self,
        MineLauncher_PreDrawCallback__FP4Moby, 1);
    if (self->mode != 0) {
        return;
    }
    player = state->player;
    if (state->cooldown > 0) {
        if (--state->cooldown <= 0) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.1f, 0, 1, 0.0f);
        }
        return;
    }
    if (state->mine == 0) {
        if (data->ammo != 0) {
            while (D_L03_00295EA4->numActive >= 4) {
                Moby *oldest = 0;
                float oldestAge = 0.0f;
                Moby *mine = D_L03_00295EA4->mobys;
                Moby *end = mine + D_L03_00295EA4->numMobys;

                for (; mine != end; mine++) {
                    if ((mine->flags & 0xF) == 1 && mine != state->mine) {
                        float age = Mine_GetAgeInFrames__FP4Moby(mine);

                        if (age > oldestAge) {
                            oldestAge = age;
                            oldest = mine;
                        }
                    }
                }
                Mine_ForceExplode__FP4Moby(oldest);
            }
            state->mine = Mine_Spawn__FP4Moby(self);
        } else {
            if (IS_FIRE_PRESSED()) {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L03_003DA700,
                    1.0f, 1.0f, 1, 1.0f, 0, 0);
                state->cooldown = 50;
            }
            return;
        }
    }
    {
        const MATRIX4 *aim;
        int canFire;

        Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticle, 0, 0, 1);
        aim = PLAYER_GetAimMatrix__FP6PLAYER(player);
        if (FIRSTPERSON_IsActive__FP6PLAYER(player)) {
            canFire = Glove_DrawReticleFirstPerson__FP4MobyPC7MATRIX4P4VEC3P7ReticlePC11GloveConfigUi(
                self, aim, &state->target, &state->reticle, &G_mineConfig_FP, 0);
        } else {
            VEC3 direction;

            Scale(&direction, &aim->row[2], 0.70710677f);
            AddScaled(&direction, &direction, &aim->row[1], 0.70710677f);
            canFire = Glove_DrawReticleRegular__FP4MobyPC4VEC3P4VEC3P7ReticlePC11GloveConfigUi(
                self, &direction, &state->target, &state->reticle, &G_mineConfig, 0);
        }
        if (canFire && (player->abilities & 0x20) && IS_FIRE_PRESSED()) {
            Mine_Fire__FP4MobyPC4VEC3T1(state->mine, &state->mine->pos, &state->target);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 2, 0.1f, 0, 1, 0.0f);
            data->ammo--;
            state->cooldown = 50;
            state->mine = 0;
        }
    }
}
