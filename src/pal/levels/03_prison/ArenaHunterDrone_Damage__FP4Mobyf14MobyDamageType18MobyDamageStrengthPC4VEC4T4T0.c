/* ArenaHunterDrone_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 184 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shrugs off every hit: shows the help text about the invincible drone at most
 * twice, a while apart, and plays the deflect sound. The drone never takes damage.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

struct VEC4;

typedef struct HunterDroneState {
    char pad_00[0x10];
    int helpDelay;                  /* 0x10 */
    unsigned int helpCount;         /* 0x14 */
} HunterDroneState;

typedef struct Moby {
    char pad_00[0x58];
    HunterDroneState *state;        /* 0x58 */
} Moby;

extern SOUND_ASSET_HANDLE g_globalSoundHandle[];
extern const char D_L03_002D0000[];

extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void HUDHELP_ForgetCurrentHelpWasShown__Fv(void);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound,
                                                                  float volume, float pitch, int b,
                                                                  float distance, unsigned char c, int d);

/* Shows a help text and lets it be shown again later. */
#define SHOW_HELP_AGAIN(text, id)                                        \
    do {                                                                 \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0);        \
        HUDHELP_ForgetCurrentHelpWasShown__Fv();                         \
    } while (0)

static __inline__ const SOUND_ASSET_HANDLE *GetSound(const SOUND_ASSET_HANDLE *sounds, int index)
{
    return &sounds[index];
}

int ArenaHunterDrone_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const struct VEC4 *position,
    const struct VEC4 *direction, Moby *attacker)
{
    HunterDroneState *state = self->state;

    if (state->helpDelay == 0 && state->helpCount < 2) {
        state->helpDelay = 1500;
        SHOW_HELP_AGAIN(D_L03_002D0000, -0x33);
        state->helpCount++;
    }
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, GetSound(g_globalSoundHandle, 6), 1.0f, 1.0f,
                                                          1, 1.0f, 0, 0);
    return 0;
}
