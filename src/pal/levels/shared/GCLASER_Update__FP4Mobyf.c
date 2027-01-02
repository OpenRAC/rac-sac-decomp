/* GCLASER_Update__FP4Mobyf -- 772 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the firing cycle of the giant ship's laser: charge, fire, cool down and
 * recharge, with its sounds, and reminds a player who keeps releasing the trigger
 * early how the weapons work. The two comparisons at the end of the firing phase
 * follow a reset of the timer to 125: the one with 18.75 never holds and the one with
 * 93.75 always does.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct GCSSOUND_Handle {
    char pad_00[0x8];
    unsigned int sound;             /* 0x08 */
} GCSSOUND_Handle;

typedef struct LaserState {
    char pad_00[0x2C];
    unsigned char firing;           /* 0x2C */
    char pad_2D[0x34 - 0x2D];
    int earlyReleases;              /* 0x34 */
    GCSSOUND_Handle sound;          /* 0x38 */
} LaserState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x58 - 0x46];
    LaserState *state;              /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;                    /* 0x70 */
} Moby;

typedef struct LevelId {
    int value;
} LevelId;

extern LevelId G_levelId;
extern const char D_L24_002592F0[];
extern const char D_L24_00259308[];
extern void GCSSOUND_Stop__FP15GCSSOUND_Handle(GCSSOUND_Handle *handle);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos, GCSSOUND_Handle *handle, int loop, int force);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0); \
    } while (0)

void GCLASER_Update__FP4Mobyf(Moby *self, float dt)
{
    LaserState *state = self->state;

    self->timer -= 1.0f;
    switch (self->mode) {
    case 0:
        if (state->firing) {
            self->mode = 1;
            self->timer = 12.0f;
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(8, 0, &state->sound, 0, 0);
        }
        break;
    case 1:
        if (self->timer < 0.0f) {
            self->mode = 2;
            self->timer = 125.0f;
            GCSSOUND_Stop__FP15GCSSOUND_Handle(&state->sound);
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(9, 0, &state->sound, 0, 0);
        }
        if (!state->firing) {
            self->mode = 3;
            self->timer = 125.0f;
            state->earlyReleases++;
            GCSSOUND_Stop__FP15GCSSOUND_Handle(&state->sound);
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(10, 0, 0, 0, 0);
        }
        break;
    case 2:
        if (self->timer < 0.0f) {
            self->mode = 3;
            self->timer = 125.0f;
            GCSSOUND_Stop__FP15GCSSOUND_Handle(&state->sound);
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(10, 0, 0, 0, 0);
        }
        if (!state->firing) {
            self->mode = 3;
            self->timer = 125.0f;
            GCSSOUND_Stop__FP15GCSSOUND_Handle(&state->sound);
            GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(10, 0, 0, 0, 0);
            if (self->timer < 18.75f) {
                state->earlyReleases++;
            }
            if (self->timer > 93.75f) {
                state->earlyReleases = -999;
            }
        }
        break;
    case 3:
        if (state->firing) {
            SHOW_HELP(D_L24_002592F0, -0xBD);
        }
        if (self->timer < 0.0f) {
            self->mode = 0;
        }
        break;
    }
    state->firing = 0;
    if (G_levelId.value != 32) {
        if (state->earlyReleases > 0 && !HUDHELP_WasShown__Fi(-0xA8)) {
            SHOW_HELP(D_L24_00259308, -0xA8);
        } else if (state->earlyReleases >= 3) {
            HUDHELP_ForgetHelpWasShown__Fi(-0xA8);
            SHOW_HELP(D_L24_00259308, -0xA8);
            state->earlyReleases = 0;
        }
    }
}
