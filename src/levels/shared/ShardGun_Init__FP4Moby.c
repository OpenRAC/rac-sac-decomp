/* ShardGun_Init__FP4Moby -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the shard gun up for the active player: clears its charge, attaches it to
 * the first person view and shows the help of the gun and of its installed mods.
 */



struct PLAYER;
struct Moby;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct SoundHandle { unsigned int id; } SoundHandle;

typedef struct ShardGunState {
    struct PLAYER *player;          /* 0x00 */
    int unk_04;
    int unk_08;
    int unk_0C;
    SoundHandle chargeSound;       /* 0x10 */
} ShardGunState;

typedef struct MobyAnim {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);    /* 0xB0 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                 /* 0x48 */
    char pad_4C[0xC];
    ShardGunState *state;           /* 0x58 */
    char pad_5C[0x18];
    unsigned short groups;          /* 0x74 */
} Moby;

extern struct PLAYER *g_pActivePlayer;
extern SoundHandle G_invalidSoundHandle;
extern const VEC3 D_L03_002D8150;
extern const VEC3 D_L03_002D8140;
extern const char D_L03_002D2E68[];
extern const char D_L03_002D2E80[];
extern const char D_L03_002D2E98[];
extern void ShardGun_PostAnimCallback__FP4Moby(Moby *moby);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(struct PLAYER *player, const VEC3 *a, const VEC3 *b, float f0, float f1, float f2, int flag);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int HUDHELP_IsHelpShowingWith__Fi(int id);
extern int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

int ShardGun_Init__FP4Moby(Moby *moby)
{
    ShardGunState *state = moby->state;

    state->player = g_pActivePlayer;
    state->unk_04 = 0;
    state->unk_08 = 0;
    state->unk_0C = 0;
    state->chargeSound = G_invalidSoundHandle;
    moby->anim->postAnim = ShardGun_PostAnimCallback__FP4Moby;
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(g_pActivePlayer, &D_L03_002D8150, &D_L03_002D8140, 0.6f, 0.4f, 10.0f, 1);

    SHOW_HELP(D_L03_002D2E68, -0x5D);
    if (!HUDHELP_IsHelpShowingWith__Fi(-0x5D)) {
        if (GADGET_IsModInstalled__FUiUi(3, 4)) {
            SHOW_HELP(D_L03_002D2E80, -0x5E);
        }
        if (!HUDHELP_IsHelpShowingWith__Fi(-0x5E)) {
            if (GADGET_IsModInstalled__FUiUi(3, 5)) {
                SHOW_HELP(D_L03_002D2E98, -0x5F);
            }
        }
    }
    WEAPON_GetGroupMask__FRUsUii(&moby->groups, 3, -1);
    return 1;
}
