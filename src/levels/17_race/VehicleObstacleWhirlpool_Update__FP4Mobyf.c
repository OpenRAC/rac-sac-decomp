/* VehicleObstacleWhirlpool_Update__FP4Mobyf -- 548 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the boats that touch the whirlpool, keeps its sound playing and
 * emits its effects while its section is active; stops the sound otherwise.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SoundHandle {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x20];
    int (*damage)(Moby *self, int kind, int amount, const VEC3 *pos, const VEC3 *dir, Moby *source, float force); /* 0x20 */
    char pad_24[0xC];
    unsigned int hash; /* 0x30 */
} MobyType;

typedef struct BoatState {
    char pad_00[0x1E];
    unsigned char unk_1E; /* 0x1E */
} BoatState;

typedef struct WhirlpoolState {
    int sound; /* 0x00 */
} WhirlpoolState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;              /* 0x30 */
    char pad_3C[4];
    MobyType *type;        /* 0x40 */
    char pad_44[0x14];
    void *state;           /* 0x58 */
    char pad_5C[0x1F];
    unsigned char section; /* 0x7B */
};

extern const VEC3 G_UpVector;
extern int G_invalidSoundHandle;
extern SoundHandle g_l06rSoundHandle[];

extern int VehicleSection_IsGroupCollidable__Fi(int group);
extern float ClankHoverBoat_GetHydrofoilOffset__FP4Moby(Moby *self);
extern void VehicleObstacleWhirlpool_EmitEffects__FP4Moby(Moby *self);
extern int MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(Moby **out, int max, const VEC3 *pos, float range, int formFlags, int typeFlags, int ignoreFlags, int category);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_StopSound__FUi(unsigned int handle);

static __inline__ const SoundHandle *GetSoundHandle(int index)
{
    return &g_l06rSoundHandle[index];
}

void VehicleObstacleWhirlpool_Update__FP4Mobyf(Moby *self, float dt)
{
    WhirlpoolState *state = self->state;

    if (VehicleSection_IsGroupCollidable__Fi(self->section)) {
        Moby *found[16];
        int count;
        int i;

        count = MOBYCOLL_FindMobysWithSphere__FPP4MobyiPC4VEC3fiii25MobyFormCollisionCategory(found, 16, &self->pos, 5.5f, 0x29, 1, 0x800A, 0);
        for (i = 0; i < count; i++) {
            Moby *boat = found[i];
            unsigned int hash = boat->type->hash;

            if (hash == 0x964444D5 || hash == 0xB69D5A62 || hash == 0xD4F39797 || hash == 0x85FDADD9) {
                BoatState *boatState = boat->state;
                float bottom = boat->pos.y - (hash == 0x85FDADD9 ? ClankHoverBoat_GetHydrofoilOffset__FP4Moby(boat) : 0.0f);

                if (boatState->unk_1E && bottom <= self->pos.y + 0.1f) {
                    boat->type->damage(boat, 0x13, 3, &self->pos, &G_UpVector, self, 1000.0f);
                }
            }
        }
        if (state->sound == G_invalidSoundHandle) {
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, GetSoundHandle(18), 1.0f, 1.0f, 1, 1.0f, 0, 0);
        }
        VehicleObstacleWhirlpool_EmitEffects__FP4Moby(self);
    } else if (state->sound != G_invalidSoundHandle) {
        MOBY_StopSound__FUi(state->sound);
        state->sound = G_invalidSoundHandle;
    }
}
