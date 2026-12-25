/* ZIPLINE_ChangeSubstates__FP7RATCHET -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Follows a change of the zipline substate: starts the riding animation and its looping
 * sound when the ride begins, then remembers the substate.
 */

struct Moby;
struct GDE_Sound;
struct SND_Positional;

typedef struct RATCHET {
    char pad_000[0x260];
    struct Moby *moby;              /* 0x260 */
    char pad_264[0x158];
    int animation;                  /* 0x3BC */
    char pad_3C0[0x6FA];
    unsigned short ziplineSubstate; /* 0xABA */
} RATCHET;

typedef struct Zipline {
    char pad_00[0x24];
    int substate;                   /* 0x24 */
    char pad_28[0xC];
    struct SND_Positional *cycleSound;  /* 0x34 */
} Zipline;

extern Zipline g_Zipline;
extern struct GDE_Sound *G_pPlayerZiplineCycleSound;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(struct Moby *moby, struct GDE_Sound *sound, struct SND_Positional **out, int a, int b, int c, int d, int e);

void ZIPLINE_ChangeSubstates__FP7RATCHET(RATCHET *self)
{
    if (self->ziplineSubstate != g_Zipline.substate) {
        if (g_Zipline.substate == 3) {
            self->animation = 0x21;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 0x21, 0.3f, 0, 1, 0.0f);
            MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(
                self->moby, G_pPlayerZiplineCycleSound, &g_Zipline.cycleSound, 0, 0, 0, 0, 0);
        }
        self->ziplineSubstate = g_Zipline.substate;
    }
}
