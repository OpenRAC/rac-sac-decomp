/* BeeMineGlove_Init__FP4Moby -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the bee mine glove: its state, reticle, animation callback, the parts
 * shown for the installed mods, the first-person placement and the help texts.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

struct PLAYER;
struct Moby;

typedef struct MobySub {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);    /* 0xB0 */
} MobySub;

typedef struct GloveState {
    char pad_00[0x1C];
    char reticle[0x2C];         /* 0x1C */
} GloveState;

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;        /* 0x46 */
    char pad_47;
    MobySub *sub;               /* 0x48 */
    char pad_4C[0xC];
    GloveState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;   /* 0x74 */
} Moby;

extern struct PLAYER *g_pActivePlayer;
extern char g_reticleDefaultParams[];
extern const VEC3 D_L03_002D6588;
extern const VEC3 D_L03_002D6598;
extern const char D_L03_002D0BA0[];     /* "ht_bee_mines_intro" */
extern const char D_L03_002D0BB8[];     /* "ht_bee_mines_mod_bee" */
extern const char D_L03_002D0BD0[];     /* "ht_bee_mines_mod_hive" */

extern void *memset(void *dst, int value, unsigned int size);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(void *reticle, int type, unsigned int a, unsigned int b, const void *params);
extern void BeeMineGlove_PostAnimCB__FP4Moby(Moby *moby);
extern int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned int group, int visible);
extern void FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(struct PLAYER *player, const VEC3 *a, const VEC3 *b, float f0, float f1, float f2, int flag);
extern void WEAPON_GetGroupMask__FRUsUii(unsigned short *mask, unsigned int group, int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int time, int a, int b);
extern int HUDHELP_IsHelpShowingWith__Fi(int id);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

/* Shows the parts of the installed mods and gives the player the gun. */
static __inline__ void SetGun(Moby *self, struct PLAYER *const *player)
{
    MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 1, GADGET_IsModInstalled__FUiUi(4, 7));
    MOBY_SetMeshGroupVisibility__FP4MobyUcb(self, 2, GADGET_IsModInstalled__FUiUi(4, 8));
    FIRSTPERSON_SetGun__FP6PLAYERPC4VEC3T1fffb(*player, &D_L03_002D6588, &D_L03_002D6598, 1.2f, 0.3f, 10.0f, 0);
}

int BeeMineGlove_Init__FP4Moby(Moby *self)
{
    GloveState *state = self->state;

    memset(state, 0, sizeof(*state));
    Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(state->reticle, 1, 0x19, 0x1A, g_reticleDefaultParams);
    self->phase = 0;
    self->sub->postAnim = BeeMineGlove_PostAnimCB__FP4Moby;
    SetGun(self, &g_pActivePlayer);
    WEAPON_GetGroupMask__FRUsUii(&self->drawFlags, 4, -1);
    self->flags |= 0x40000;
    SHOW_HELP(D_L03_002D0BA0, -0x43);
    if (!HUDHELP_IsHelpShowingWith__Fi(-0x43)) {
        if (GADGET_IsModInstalled__FUiUi(4, 7))
            SHOW_HELP(D_L03_002D0BB8, -0x44);
        if (!HUDHELP_IsHelpShowingWith__Fi(-0x44)) {
            if (GADGET_IsModInstalled__FUiUi(4, 8))
                SHOW_HELP(D_L03_002D0BD0, -0x45);
        }
    }
    return 1;
}
