/* ClankHoverBoat_Init__FP4Moby -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up Clank's hover boat: hover vehicle, spray, three trails and the engine
 * sound.
 */

typedef struct SoundHandle { int data[2]; } SoundHandle;
typedef struct SoundCrossfader { int data[4]; unsigned char active; } SoundCrossfader;
typedef struct SoundCrossfaderConfig { int data[4]; } SoundCrossfaderConfig;
typedef struct BoatTrail { int data[8]; } BoatTrail;
typedef struct BoatSpray { int data; } BoatSpray;
struct Moby;

typedef struct AnimSet {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);    /* 0xB0 */
} AnimSet;

typedef struct HoverBoat {
    char pad_00[0xD0];
    const void *constraints;                /* 0xD0 */
    char pad_D4[0x1C];
    const void *vtable;                     /* 0xF0 */
    char pad_F4[0xE8];
    void *effects;                          /* 0x1DC */
    int unk_1E0;                            /* 0x1E0 */
    int unk_1E4;                            /* 0x1E4 */
    int unk_1E8;                            /* 0x1E8 */
    int unk_1EC;                            /* 0x1EC */
    unsigned char unk_1F0;                  /* 0x1F0 */
    int unk_1F4;                            /* 0x1F4 */
    int unk_1F8;                            /* 0x1F8 */
    BoatTrail trails[3];                    /* 0x1FC */
    BoatSpray sprays[2];                    /* 0x25C */
    char pad_264[0xC];
    unsigned char unk_270;                  /* 0x270 */
    SoundCrossfader engine;                 /* 0x274 */
} HoverBoat;

typedef struct Moby {
    char pad_00[0x48];
    AnimSet *animSet;                       /* 0x48 */
    char pad_4C[0xC];
    HoverBoat *state;                       /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;               /* 0x74 */
} Moby;

extern const char _vt$21ClankHoverBoatContent[];
extern char D_L17_001F9F80[];
extern const char D_L17_0032CDB0[];
extern const char D_L17_0022F240[];
extern const SoundCrossfaderConfig D_L17_001FA058;
extern SoundHandle g_l06rSoundHandle[];
extern void ClankVehicleHover_Init__FP4MobyPC23ClankVehicleHoverConfig(Moby *moby, const void *config);
extern void ClankHoverBoat_PostAnimCallback__FP4Moby(Moby *moby);
extern void BoatSpray_Reset__FP9BoatSpray(void *spray);
extern void BoatTrail_Init__FP9BoatTrailPC15BoatTrailConfig(void *trail, const void *config);
extern void SoundCrossfader_Init__FP15SoundCrossfader(SoundCrossfader *f);
extern void SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(SoundCrossfader *f, Moby *m, const SoundHandle *h, const SoundCrossfaderConfig *c, float volume);

static __inline__ SoundHandle *Sound(int i) { return &g_l06rSoundHandle[i]; }

static __inline__ void Construct(HoverBoat *boat)
{
    if (boat != 0) {
        boat->vtable = _vt$21ClankHoverBoatContent;
        boat->effects = 0;
    }
}

int ClankHoverBoat_Init__FP4Moby(Moby *moby)
{
    HoverBoat *boat = moby->state;

    Construct(boat);
    ClankVehicleHover_Init__FP4MobyPC23ClankVehicleHoverConfig(moby, D_L17_001F9F80);
    moby->drawFlags = 0x2C1;
    moby->animSet->postAnim = ClankHoverBoat_PostAnimCallback__FP4Moby;
    boat->constraints = D_L17_0032CDB0;
    boat->effects = 0;
    boat->unk_1E0 = 0;
    boat->unk_1E4 = 0;
    boat->unk_1EC = 0;
    boat->unk_1E8 = 0;
    boat->unk_1F0 = 0;
    boat->unk_270 = 0;
    boat->unk_1F4 = 0;
    boat->unk_1F8 = 0;
    BoatSpray_Reset__FP9BoatSpray(&boat->sprays[0]);
    BoatSpray_Reset__FP9BoatSpray(&boat->sprays[1]);
    BoatTrail_Init__FP9BoatTrailPC15BoatTrailConfig(&boat->trails[0], D_L17_0022F240);
    BoatTrail_Init__FP9BoatTrailPC15BoatTrailConfig(&boat->trails[1], D_L17_0022F240);
    BoatTrail_Init__FP9BoatTrailPC15BoatTrailConfig(&boat->trails[2], D_L17_0022F240);
    SoundCrossfader_Init__FP15SoundCrossfader(&boat->engine);
    SoundCrossfader_Start__FP15SoundCrossfaderP4MobyPC18SOUND_ASSET_HANDLEPC21SoundCrossfaderConfigf(&boat->engine, moby, Sound(23), &D_L17_001FA058, 1.0f);
    return 1;
}
