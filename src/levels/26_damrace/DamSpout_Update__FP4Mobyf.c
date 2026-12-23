/* DamSpout_Update__FP4Mobyf -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs a water spout of the dam race through its idle, charging and spraying
 * phases; it is reset while its section of the track is not drawn.
 */

typedef struct {
    unsigned int word_00;
    unsigned int word_04;
} SoundHandle;

typedef struct {
    char pad_00[0x7B];
    unsigned char group; /* 0x7B */
} Section;

typedef struct {
    float idleTime;   /* 0x00 */
    float chargeTime; /* 0x04 */
    float sprayTime;  /* 0x08 */
    float startDelay; /* 0x0C */
    Section *section; /* 0x10 */
} Params;

typedef struct {
    char pad_00[0x10];
    int sound; /* 0x10 */
} State;

typedef struct {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
    char pad_46[0xE];
    Params *params;     /* 0x54 */
    State *state;       /* 0x58 */
    char pad_5C[0x14];
    float timer;        /* 0x70 */
} Moby;

extern SoundHandle D_L26_00336A60;
extern int G_invalidSoundHandle;
extern int VehicleSection_IsGroupRendering__Fi(int group);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SoundHandle *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void DamSpout_DoEffectsCharging__FP4Moby(Moby *self);
extern void DamSpout_DoEffectsOn__FP4Moby(Moby *self);
extern void DamSpout_PushVehicles__FP4Moby(Moby *self);

void DamSpout_Update__FP4Mobyf(Moby *self, float dt)
{
    Params *params = self->params;
    State *state = self->state;

    self->timer -= dt;
    if (!VehicleSection_IsGroupRendering__Fi(params->section->group)) {
        if (SOUND_IsHandleValid__FUi(state->sound)) {
            MOBY_StopSound__FUi(state->sound);
            state->sound = G_invalidSoundHandle;
        }
        self->mode = 0;
        self->timer = params->startDelay;
        return;
    }
    switch (self->mode) {
    case 0:
        if (self->timer <= 0.0f) {
            self->mode = 1;
            self->timer = params->chargeTime;
        }
        break;
    case 1:
        if (self->timer > 0.0f) {
            DamSpout_DoEffectsCharging__FP4Moby(self);
        } else {
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L26_00336A60, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            self->mode = 2;
            self->timer = params->sprayTime;
        }
        break;
    case 2:
        if (self->timer > 0.0f) {
            DamSpout_DoEffectsOn__FP4Moby(self);
            DamSpout_PushVehicles__FP4Moby(self);
        } else {
            MOBY_StopSound__FUi(state->sound);
            self->mode = 0;
            self->timer = params->idleTime;
        }
        break;
    }
}
