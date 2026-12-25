/* ClankVehicleHover_Init__FP4MobyPC23ClankVehicleHoverConfig -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the hovering vehicle: its idle animation, its ammunition, the four reticles
 * of the automatic aim and the sound of the engine. The result of the help
 * reset is not used.
 */

typedef struct ReticleParams ReticleParams;
typedef struct SoundCrossfaderConfig SoundCrossfaderConfig;
typedef struct ClankVehicleConfig ClankVehicleConfig;
typedef struct ClankVehicleHoverConfig ClankVehicleHoverConfig;
typedef struct SOUND_ASSET_HANDLE { int handle; } SOUND_ASSET_HANDLE;
typedef struct Reticle { int data[10]; } Reticle;
typedef struct SoundCrossfader { int data[5]; } SoundCrossfader;

typedef struct VehicleVars {
    char pad_000[0xFC];
    int unk_0FC;                    /* 0x0FC */
    int unk_100;                    /* 0x100 */
    Reticle reticles[4];            /* 0x104 */
    char pad_1A4[0x1C];
    unsigned char unk_1C0;          /* 0x1C0 */
    SoundCrossfader engine;         /* 0x1C4 */
    int idleTimer;                  /* 0x1D8 */
} VehicleVars;

typedef struct Moby {
    char pad_00[0x58];
    VehicleVars *vars;              /* 0x58 */
} Moby;

extern SOUND_ASSET_HANDLE g_rssSoundHandle[];
extern const ReticleParams D_L17_00230EE8;
extern const SoundCrossfaderConfig D_L17_001FABF0;

extern void ClankVehicle_Init__FP4MobyPC18ClankVehicleConfig(Moby *moby, const ClankVehicleConfig *config);
extern void ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(Moby *moby, int anim, float blend);
extern void Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(Reticle *reticle, int type, unsigned int a, unsigned int b, const ReticleParams *params);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void SoundCrossfader_Init__FP15SoundCrossfader(SoundCrossfader *fader);
extern void SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(
    SoundCrossfader *fader, Moby *moby, const SOUND_ASSET_HANDLE *sound, const SoundCrossfaderConfig *config, float volume);

static __inline__ const SOUND_ASSET_HANDLE *GetSound(const SOUND_ASSET_HANDLE *sounds, int index)
{
    return &sounds[index];
}

void ClankVehicleHover_Init__FP4MobyPC23ClankVehicleHoverConfig(Moby *self, const ClankVehicleHoverConfig *config)
{
    VehicleVars *vars;
    int i;

    ClankVehicle_Init__FP4MobyPC18ClankVehicleConfig(self, (const ClankVehicleConfig *)config);
    ClankVehicleHover_BlendAnim__FP4Moby21ClankVehicleHoverAnimf(self, 1, 0.1f);
    vars = self->vars;
    vars->unk_100 = 8;
    vars->unk_0FC = 12;
    vars->idleTimer = 0;
    for (i = 0; i < 4; i++)
        Reticle_Init__FP7Reticle11ReticleTypeUiUiPC13ReticleParams(&vars->reticles[i], 7, 0xA9, 0xAA, &D_L17_00230EE8);
    vars->unk_1C0 = 0;
    HUDHELP_ForgetHelpWasShown__Fi(-0x192);
    SoundCrossfader_Init__FP15SoundCrossfader(&vars->engine);
    SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(
        &vars->engine, self, GetSound(g_rssSoundHandle, 2), &D_L17_001FABF0, 1.0f);
}
