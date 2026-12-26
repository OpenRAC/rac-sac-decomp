/* HoloDisguise_Spawn__FPC16MonocleEnemyInfoP4Mobyb -- 656 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the holographic disguise of a scanned enemy over the player, sets
 * its tint, glow and sound, and hides or fades the player beneath it.
 */

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x04];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x28];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct ApeObj {
    char pad_00[0xA0];
    unsigned long long field_A0 : 41;       /* 0xA0 */
    unsigned long long alpha : 8;
    unsigned long long field_A6 : 15;
} ApeObj;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    unsigned char field_47;         /* 0x47 */
    char pad_48[0x04];
    ApeObj *object;                 /* 0x4C */
    char pad_50[0x08];
    void *state;                    /* 0x58 */
    char pad_5C[0x08];
    unsigned int flags;             /* 0x64 */
    unsigned int tint;              /* 0x68 */
    unsigned int color;             /* 0x6C */
    char pad_70[0x04];
    unsigned short drawFlags;       /* 0x74 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
    unsigned int abilities;         /* 0x264 */
    unsigned int field_268;         /* 0x268 */
} PLAYER;

typedef struct MonocleEnemyInfo {
    char pad_00[0x2C];
    int kind;                       /* 0x2C */
    char pad_30[0x0C];
    unsigned int anim;              /* 0x3C */
    char pad_40[0x0A];
    unsigned short drawFlags;       /* 0x4A */
} MonocleEnemyInfo;

typedef struct MobyGlowParams {
    char pad_00[0x28];
} MobyGlowParams;

typedef struct DisguiseLook {
    unsigned int alpha;             /* 0x00 */
    MobyGlowParams glow;            /* 0x04 */
} DisguiseLook;

typedef struct HoloDisguiseState {
    const MonocleEnemyInfo *info;   /* 0x00 */
    Moby *mark;                     /* 0x04 */
    char pad_08[0x04];
    int sound;                      /* 0x0C */
} HoloDisguiseState;

typedef struct DisguiseSize {
    float value;                    /* 0x00 */
} DisguiseSize;

extern PLAYER *g_pActivePlayer;
extern unsigned int g_holoDisguise_scanline;
extern DisguiseLook D_L01_002AC230[];
extern DisguiseSize D_L01_0026BD58;         /* full size of the disguise */
extern DisguiseSize D_L01_0026BD5C;         /* current size of the disguise */
extern const SoundHandle D_L01_003ACE88;

extern void HoloDisguise_Destroy__Fv(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const void *m, int n);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MobyGlow_Start__FP4MobyPC14MobyGlowParamsUiPCUc(Moby *moby, const MobyGlowParams *params, unsigned int texture, const unsigned char *parts);
extern Moby *HoloMonocleMark_Spawn__FPC16MonocleEnemyInfoP4Moby(const MonocleEnemyInfo *info, Moby *enemy);

Moby *HoloDisguise_Spawn__FPC16MonocleEnemyInfoP4Mobyb(const MonocleEnemyInfo *info, Moby *enemy, int instant)
{
    PLAYER *player = g_pActivePlayer;
    Moby *moby;

    HoloDisguise_Destroy__Fv();
    moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x8592315A, enemy->type->forms[enemy->form].id, player, 0);
    if (moby != 0) {
        HoloDisguiseState *state = (HoloDisguiseState *)moby->state;
        unsigned int color;

        MOBY_SnapMobyAnim__FP4MobyUif(moby, info->anim, 0.0f);
        state->info = info;
        color = (D_L01_002AC230[info->kind].alpha << 24) | 0xFFFF66;
        if (info->drawFlags != 0) {
            moby->drawFlags = info->drawFlags;
        } else {
            moby->drawFlags = enemy->drawFlags;
        }
        moby->field_47 = enemy->field_47;
        moby->flags |= 0x40;
        moby->color = color;
        moby->tint = color;
        if (enemy->type->id == 0x49D8EF0F) {
            D_L01_0026BD58.value = 1.75f;
        } else {
            D_L01_0026BD58.value = 1.0f;
        }
        if (moby->object != 0) {
            moby->object->alpha = D_L01_002AC230[info->kind].alpha;
        }
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003ACE88, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        MobyGlow_Start__FP4MobyPC14MobyGlowParamsUiPCUc(moby, &D_L01_002AC230[info->kind].glow, g_holoDisguise_scanline, 0);
        if (instant) {
            player->moby->flags |= 0x40;
            player->moby->tint = 0x00FFFFFF;
            D_L01_0026BD5C.value = D_L01_0026BD58.value;
            moby->mode = 2;
        } else {
            player->moby->flags |= 0x40;
            player->moby->tint = 0xFFFFFFFF;
            D_L01_0026BD5C.value = 0.01f;
            moby->mode = 0;
        }
        player->field_268 |= 2;
        state->mark = HoloMonocleMark_Spawn__FPC16MonocleEnemyInfoP4Moby(state->info, enemy);
    }
    return moby;
}
