/* GasTrapController_Update__FP4Mobyf -- 1152 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the gas trap: waits for a laser to be tripped and shuts the doors, then
 * fills the room with gas that hurts the player until a door has been opened,
 * and finally lets the fog fade out.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    char pad_44;
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

#define NUM_LASERS 8
#define LASER_TYPE 0xBAA79360
#define FRAME_TIME (1.0f / 25.0f)

typedef struct GasTrapParams {
    Moby *door;                     /* 0x00 */
    Moby *secondDoor;               /* 0x04, may be missing */
    Moby *lasers[NUM_LASERS];       /* 0x08 */
    Moby *emitters[2];              /* 0x28 */
} GasTrapParams;

typedef struct GasTrapState {
    char pad_00[0x10];
    unsigned char fogAlpha;         /* 0x10 */
    char pad_11[3];
    unsigned int sounds[2];         /* 0x14 */
} GasTrapState;

typedef struct PLAYER {
    char pad_00[0x20];
    VEC4 up;                        /* 0x20 */
    char pad_30[0x25C];
    int unk_28C;                    /* 0x28C */
} PLAYER;

typedef struct SoundHandle {
    unsigned int unk_00;
    unsigned int unk_04;
} SoundHandle;

extern unsigned char g_skillPointTempData[];
extern PLAYER *g_pActivePlayer;
extern SoundHandle D_L29_003C1268[];
extern const char D_L29_002BC048[];     /* "ht_gas_trap" */

extern int GasTrapController_IsLaserTripped__FP4Moby(Moby *laser);
extern void GuardLaser_TurnOff__FP4Moby(Moby *laser);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SoundHandle *handle, const VEC4 *pos, float volume, float pitch, int a, float b,
    float c, float d);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a,
                                         int b);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void GasTrapController_DrawEmission__FP4Moby(Moby *self);
extern void GasTrapController_DrawFog__FP4Moby(Moby *self);
extern float ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(unsigned int target, const VEC4 *pos);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
    float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source, int a);

static __inline__ void Negate(VEC4 *out, const VEC4 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
    out->w = 0.0f;
}

/* Starts moving a door that is at rest; one that has already moved is left alone. */
static __inline__ void StartDoor(Moby *door)
{
    if (door->mode == 4)
        return;
    if (door->mode == 0) {
        door->timer = 0.0f;
        door->mode = 1;
    }
}

static __inline__ Moby **LaserAt(GasTrapParams *params, unsigned int i)
{
    return &params->lasers[i];
}

/* True if one of the lasers has been tripped, which also spoils a skill point under way. */
static __inline__ int CheckLasers(const GasTrapParams *params)
{
    unsigned int i;
    int tripped = 0;

    for (i = 0; i < NUM_LASERS; i++) {
        Moby *laser = params->lasers[i];

        if (laser != 0 && GasTrapController_IsLaserTripped__FP4Moby(laser)) {
            if (g_skillPointTempData[0xE] > 0 && g_skillPointTempData[0xE] < 0x40)
                g_skillPointTempData[0xE] = 0x80;
            tripped = 1;
            break;
        }
    }
    return tripped;
}

/* Shows a help message and restarts the timer that counts to its repetition. */
#define SHOW_HELP(self, text, id)                                       \
    do {                                                                \
        HUDHELP_showHelp__FPCciUibT3((text), (id), 0xFFFFFFFF, 1, 0);   \
        (self)->timer = 0.0f;                                           \
    } while (0)

void GasTrapController_Update__FP4Mobyf(Moby *self, float dt)
{
    GasTrapParams *params = self->params;
    GasTrapState *state = self->state;
    unsigned int i;
    int saved;
    VEC4 dir;

    switch (self->mode) {
    case 0:
        if (CheckLasers(params)) {
            for (i = 0; i < NUM_LASERS; i++) {
                if (*LaserAt(params, i) != 0) {
                    if ((*LaserAt(params, i))->type->id == LASER_TYPE)
                        GuardLaser_TurnOff__FP4Moby(*LaserAt(params, i));
                    else
                        MOBY_DestroyMoby__FP4MobybN21(*LaserAt(params, i), 1, 1, 1);
                    *LaserAt(params, i) = 0;
                }
            }

            SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L29_003C1268[1], &params->emitters[0]->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            state->sounds[0] = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L29_003C1268[0], &params->emitters[0]->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            state->sounds[1] = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
                &D_L29_003C1268[0], &params->emitters[1]->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        }
        if (params->lasers[0] == 0) {
            StartDoor(params->door);
            if (params->secondDoor != 0)
                StartDoor(params->secondDoor);
            SHOW_HELP(self, D_L29_002BC048, -0xDA);
            self->mode = 1;
        }
        break;

    case 1:
        self->timer += FRAME_TIME;
        if (params->door->mode == 4 || (params->secondDoor != 0 && params->secondDoor->mode == 4)) {
            self->mode = 2;
        } else {
            GasTrapController_DrawEmission__FP4Moby(self);
            GasTrapController_DrawFog__FP4Moby(self);
            if (state->fogAlpha < 0xAC)
                state->fogAlpha++;
            if (self->timer >= 10.0f) {
                HUDHELP_ForgetHelpWasShown__Fi(-0x4D);
                HUDHELP_showHelp__FPCciUibT3(0, -0x4D, 0xFFFFFFFF, 1, 0);
                self->timer = 0.0f;
            }
            Negate(&dir, &g_pActivePlayer->up);
            g_pActivePlayer->unk_28C = 0;
            PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
                1.5f * FRAME_TIME, 0, 0, &self->pos, &dir, self, 0);
        }
        break;

    case 2:
        GasTrapController_DrawEmission__FP4Moby(self);
        if (state->fogAlpha != 0) {
            state->fogAlpha--;
            GasTrapController_DrawFog__FP4Moby(self);
        }
        if (ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(0, &params->emitters[0]->pos) <= 1.0f
            || ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(0, &params->emitters[1]->pos) <= 1.0f) {
            Negate(&dir, &g_pActivePlayer->up);
            saved = g_pActivePlayer->unk_28C;
            g_pActivePlayer->unk_28C = 0;
            PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
                1.5f * FRAME_TIME, 0, 0, &self->pos, &dir, self, 0);
            g_pActivePlayer->unk_28C = saved;
        }
        break;
    }
}
