/* DamLawnmower_FindThingsAndHurtThem__FP4Moby -- 668 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Swings the blade at whatever stands in front of the lawnmower. Every damageable moby in reach
 * is hurt; the cactus pirates it finishes off count towards a skill point, which unlocks at the
 * twentieth. Finishing one off also plays the sound, starts the cooldown and starts the cutting
 * animation, or starts it again when it is well under way.
 *
 * As in the retail code, the center is first built in a cleared temporary and copied, and its x
 * and z are then overwritten.
 *
 * C++ source: the vector type holds an unnamed union, its members by name or as an array.
 */

typedef struct VEC3 {
    union {
        struct { float x, y, z; };
        float axis[3];
    };
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int a, b;
} SOUND_ASSET_HANDLE;

typedef struct DamLawnmowerState {
    char pad_00[0x38];
    float cooldown;                 /* 0x38 */
    int hitMode;                    /* 0x3C */
} DamLawnmowerState;

typedef struct MobyType {
    char pad_00[0x20];
    void *damage;                   /* 0x20 */
    char pad_24[0xC];
    unsigned int nameHash;          /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    DamLawnmowerState *state;       /* 0x58 */
} Moby;

/* What the skill points of this level remember between visits. */
typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char piratesMown;      /* 0x08 */
    char pad_09[3];
    unsigned char lawnmowerDone;    /* 0x0C */
} SkillPointTempData;

extern "C" SkillPointTempData g_skillPointTempData;
extern "C" SOUND_ASSET_HANDLE D_L27_00340FA8;
extern "C" int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern "C" int ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(Moby *target, unsigned int source, unsigned int attack, VEC3 *dir, VEC3 *pos, Moby *attacker);
extern "C" unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int index, unsigned char bit);
extern "C" void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern "C" void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern "C" int SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(SOUND_ASSET_HANDLE *asset);
extern "C" unsigned int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int follow, float range, unsigned char a, unsigned char b);
extern "C" int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern "C" float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern "C" void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float time);
extern "C" void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

/* The sound code takes its handle by value: it gets the address of a copy. */
static __inline__ int IsSoundValid(SOUND_ASSET_HANDLE asset)
{
    return SOUND_IsSoundAssetValid__FG18SOUND_ASSET_HANDLE(&asset);
}

/* The point at a distance along a direction, on the ground plane only. */
static __inline__ void PointAlongFlat(VEC3 *out, const VEC3 *start, const VEC3 *direction, float distance)
{
    out->x = start->x + direction->x * distance;
    out->z = start->z + direction->z * distance;
}

extern "C" void DamLawnmower_FindThingsAndHurtThem__FP4Moby(Moby *self)
{
    DamLawnmowerState *state = self->state;
    Moby *found[16];
    VEC3 center = { { { 0.0f, self->pos.y, 0.0f } } };
    int hit = 0;
    unsigned int count;
    unsigned int i;

    PointAlongFlat(&center, &self->pos, &self->forward, 4.0f);
    count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 16, &center, 3.0f, 0x29, 1, 0x22, 1);
    for (i = 0; i < count; i++) {
        Moby *moby = found[i];

        if (moby->type->damage != 0
            && ENEMYSTATS_DamageMoby__FP4MobyUiUiP4VEC3T3T0(moby, 0x380FE9A4, 0x380FE9A4, &self->forward, &self->pos, self) == 3
            && moby->type->nameHash == 0xEF76F84F) {
            if (!GLOBAL_GetFlagBit__FUiUc(0x1F, 1)) {
                if (++g_skillPointTempData.piratesMown >= 20) {
                    HUD_oneLiner__FPCcUi(0, 0x765);
                    GLOBAL_SetFlagBit__FUiUcUc(0x1F, 0xFF, 1);
                    g_skillPointTempData.lawnmowerDone = 0x40;
                }
            }
            hit = 1;
            state->hitMode = moby->mode;
        }
    }
    if (hit) {
        if (IsSoundValid(D_L27_00340FA8)) {
            MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L27_00340FA8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        state->cooldown = 1.5f;
        if (MOBY_GetMobyAnim__FPC4Moby(self) == 3) {
            if (MOBY_GetMobyAnimTime__FPC4Moby(self) >= 0.6666667f) {
                MOBY_SnapMobyAnim__FP4MobyUif(self, 3, 0.0f);
            }
        } else {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 3, 0.125f, 0, 1, 0.0f);
        }
    }
}
