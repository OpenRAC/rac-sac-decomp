/* ClankSnowboard_SpecialAnimateCallback__FP4MobyPv -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Animates Clank on the snowboard, mixing the ground animations when asked to,
 * and drops a mine at the right moment of the drop animation.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct ANIM_Instance ANIM_Instance;

typedef struct ANIM_Mixer {
    int unk_00;
    ANIM_Instance *first;       /* 0x04 */
    ANIM_Instance *second;      /* 0x08 */
    char pad_0C[8];
    unsigned char lodLevel;     /* 0x14 */
    char pad_15[2];
    unsigned char unk_17;       /* 0x17 */
    unsigned short flags;       /* 0x18 */
    char pad_1A[0x9A];
    void (*callback)(struct Moby *moby);    /* 0xB4 */
} ANIM_Mixer;

typedef struct SnowboardState {
    char pad_00[0x15C];
    int anim;                   /* 0x15C */
    char pad_160[0xC];
    int flags;                  /* 0x16C */
    int mines;                  /* 0x170 */
} SnowboardState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0xC];
    ANIM_Mixer *mixer;          /* 0x48 */
    char pad_4C[0xC];
    SnowboardState *state;      /* 0x58 */
} Moby;

extern const char D_L08_00222D90[];
extern void ANIM_Begin__Fv(void);
extern void ANIM_End__Fv(void);
extern void ANIM_SetLODLevel__FUi(unsigned int level);
extern void ANIM_Animate__FP13ANIM_InstanceT0iib(ANIM_Instance *instance, ANIM_Instance *other, int a2, int a3, int a4);
extern void ANIM_ApplyManipulators__FP10ANIM_Mixerb(ANIM_Mixer *mixer, int apply);
extern void ClankSnowboard_MixGroundAnims__FP4Moby(Moby *moby);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void VehicleMine_Create__FPC4VEC3Ui(const VEC3 *position, unsigned int id);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

static __inline__ int IsPlayingAnim(const SnowboardState *state, int anim)
{
    return state->anim == anim;
}

void ClankSnowboard_SpecialAnimateCallback__FP4MobyPv(Moby *moby, void *data)
{
    SnowboardState *state = moby->state;
    ANIM_Mixer *mixer;

    ANIM_Begin__Fv();
    mixer = moby->mixer;
    ANIM_SetLODLevel__FUi(mixer->lodLevel);
    if (state->flags & 2) {
        ClankSnowboard_MixGroundAnims__FP4Moby(moby);
    } else {
        if (!(mixer->flags & 2) || mixer->second == 0) {
            if (mixer->first != 0)
                ANIM_Animate__FP13ANIM_InstanceT0iib(mixer->first, 0, 0, 0, 0);
        }
        if (mixer->second != 0)
            ANIM_Animate__FP13ANIM_InstanceT0iib(mixer->second, 0, 0, 0, (mixer->flags >> 2) & 1);
    }
    mixer->unk_17 = 0;
    if (moby->mixer->callback != 0)
        moby->mixer->callback(moby);
    ANIM_ApplyManipulators__FP10ANIM_Mixerb(moby->mixer, 1);
    ANIM_End__Fv();

    if (state->flags & 8) {
        if (!IsPlayingAnim(state, 0x10)) {
            state->flags &= ~8;
        } else if (MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 1.0f / 3.0f) {
            state->mines--;
            SHOW_HELP(D_L08_00222D90, -0x197);
            VehicleMine_Create__FPC4VEC3Ui(&moby->pos, 0x33948147);
            state->flags &= ~8;
        }
    }
}
