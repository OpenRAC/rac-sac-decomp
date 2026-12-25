/* ClankHoverBoat_Term__FP4Moby -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the hover boat: releases its effects and trails and fades out the engine
 * sound. The original tests the address of the sound's active flag, not the flag,
 * so that test always holds. The result of an effect's stop method is not used.
 */

typedef struct Moby {
    char pad_00[0x58];
    struct HoverBoat *state;        /* 0x58 */
} Moby;

/* Something attached to a vehicle, released with it. */
typedef struct EffectMethod { short offset, pad_02; void (*call)(void *self, Moby *owner); } EffectMethod;
typedef struct EffectEndMethod { short offset, pad_02; int (*call)(void *self, Moby *owner); } EffectEndMethod;

typedef struct VehicleEffectTable {
    EffectMethod slot0, slot1, release, slot3;
    EffectEndMethod stop;           /* 0x20 */
} VehicleEffectTable;

typedef struct VehicleEffect {
    int unk_00[2];
    const VehicleEffectTable *table; /* 0x08 */
} VehicleEffect;

typedef struct SoundCrossfader { int data[4]; unsigned char active; } SoundCrossfader;
typedef struct SoundCrossfaderConfig { int data[4]; } SoundCrossfaderConfig;
typedef struct BoatTrail { int data[8]; } BoatTrail;

typedef struct HoverBoat {
    char pad_00[0x1DC];
    VehicleEffect *effects;         /* 0x1DC */
    char pad_1E0[0x1C];
    BoatTrail trails[3];            /* 0x1FC */
    char pad_25C[0x18];
    SoundCrossfader engine;         /* 0x274 */
} HoverBoat;

extern const SoundCrossfaderConfig D_L17_001FA058;
extern void ClankVehicle_Term__FP4Moby(Moby *moby);
extern void PAR_DestroyGroup__FP9PAR_Group(void *group);
extern void SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig(SoundCrossfader *fader, const SoundCrossfaderConfig *config);

static __inline__ void ReleaseEffects(VehicleEffect **list, Moby *moby)
{
    while (*list) {
        VehicleEffect *e = *list;

        e->table->stop.call((char *)e + e->table->stop.offset, moby);
        e->table->release.call((char *)e + e->table->release.offset, moby);
    }
}

void ClankHoverBoat_Term__FP4Moby(Moby *moby)
{
    HoverBoat *boat = moby->state;

    ClankVehicle_Term__FP4Moby(moby);
    ReleaseEffects(&boat->effects, moby);
    PAR_DestroyGroup__FP9PAR_Group(&boat->trails[0]);
    PAR_DestroyGroup__FP9PAR_Group(&boat->trails[1]);
    PAR_DestroyGroup__FP9PAR_Group(&boat->trails[2]);
    if (&boat->engine.active)
        SoundCrossfader_Stop__FP15SoundCrossfaderPC21SoundCrossfaderConfig(&boat->engine, &D_L17_001FA058);
}
