/* Walloper_Init__FP4Moby -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the Walloper state, creates its wisp particle group, installs the
 * callbacks, hides the mod meshes and shows the help texts of the gadget.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct WalloperState {
    char pad_00[0x1C];
    int unk_1C;                 /* 0x1C */
    int unk_20;                 /* 0x20 */
    int unk_24;                 /* 0x24 */
    int unk_28;                 /* 0x28 */
    int unk_2C;                 /* 0x2C */
    unsigned char unk_30;       /* 0x30 */
    VEC3 unk_34;                /* 0x34 */
    VEC3 unk_40;                /* 0x40 */
    char pad_4C[0x8C - 0x4C];
    int unk_8C;                 /* 0x8C */
    char pad_90[0xD0 - 0x90];
    int unk_D0;                 /* 0xD0 */
    char wispGroup[0x14];       /* 0xD4 */
    int boltCount;              /* 0xE8 */
    char pad_EC[0x100 - 0xEC];
    float unk_100;              /* 0x100 */
} WalloperState;

struct Moby;

typedef struct AnimData {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);    /* 0xB0 */
} AnimData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x48 - 0x3C];
    AnimData *anim;             /* 0x48 */
    char pad_4C[0x58 - 0x4C];
    WalloperState *state;       /* 0x58 */
    char pad_5C[0x74 - 0x5C];
    unsigned short drawFlags;   /* 0x74 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x340];
    void (*jumpFire)(struct PLAYER *player, Moby *moby, unsigned int *buttons);     /* 0x340 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
typedef struct WispSystem {
    int id;                     /* 0x00 */
} WispSystem;

extern WispSystem D_L03_002966B8;
extern void PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(void *group, int system, int mode);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int gadget, int id);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned int group, int visible);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int HUDHELP_IsHelpShowingWith__Fi(int id);
extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void Walloper_JumpFire__FP6PLAYERP4MobyPUi(PLAYER *player, Moby *moby, unsigned int *buttons);
extern void Walloper_PostAnimCB__FP4Moby(Moby *moby);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

int Walloper_Init__FP4Moby(Moby *moby)
{
    WalloperState *state = moby->state;
    PLAYER *player = g_pActivePlayer;

    state->unk_100 = 0.2f;
    state->unk_30 = 0;
    state->unk_1C = 0;
    state->unk_20 = 0;
    state->unk_24 = 0;
    state->unk_28 = 0;
    state->unk_2C = 0;
    state->unk_8C = 0;
    state->unk_D0 = 0;
    state->boltCount = 0;
    CopyVec3(&state->unk_34, &moby->pos);
    PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(state->wispGroup, D_L03_002966B8.id, 0);
    player->jumpFire = Walloper_JumpFire__FP6PLAYERP4MobyPUi;
    moby->anim->postAnim = Walloper_PostAnimCB__FP4Moby;
    WEAPON_GetGroupMask__FRUsUii(&moby->drawFlags, 6, -1);
    MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 2, 0);
    MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 3, 0);
    CopyVec3(&state->unk_40, &moby->pos);
    SHOW_HELP("ht_walloper_intro", -106);
    if (!HUDHELP_IsHelpShowingWith__Fi(-106)) {
        if (GADGET_IsModInstalled__FUiUi(6, 13)) {
            SHOW_HELP("ht_walloper_speed", -107);
        }
        if (!HUDHELP_IsHelpShowingWith__Fi(-107)) {
            if (GADGET_IsModInstalled__FUiUi(6, 14)) {
                SHOW_HELP("ht_walloper_static_wave", -108);
            }
        }
    }
    return 1;
}
