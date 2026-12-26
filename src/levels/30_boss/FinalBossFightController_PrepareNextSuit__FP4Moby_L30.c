/* FinalBossFightController_PrepareNextSuit__FP4Moby -- 592 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Chooses the suit Klunk wears next: a fixed order with an introduction for the
 * first three, then a random one, and prepares it for activation. Returns the suit now current.
 */

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;               /* 0x30 */
    void *type;             /* 0x40 */
    unsigned char form;     /* 0x44 */
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
    char pad_47[0xD];
    void *params;           /* 0x54 */
    void *state;            /* 0x58 */
} Moby;

typedef struct {
    int unk_00;
    int status;             /* 0x04 */
} BossSuit;

typedef struct {
    int phase;              /* 0x00 */
    int suit;               /* 0x04 */
    BossSuit suits[3];      /* 0x08 */
    char pad_20[0x40];
    unsigned char unk_60;
    unsigned char unk_61;
    unsigned char unk_62;
} BossFightState;

typedef struct {
    Moby *moby;
} MobyLink;

typedef struct {
    MobyLink arena;         /* 0x00 */
    MobyLink klunk;         /* 0x04 */
    MobyLink links[4];      /* 0x08 */
} BossFightParams;

extern int HUDHELP_WasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern float Klunk_GetCurrentHPPercent__FP4Moby(Moby *klunk);
extern int rand(void);
extern void FinalBossFightController_SetSuitStatus__FP4Moby9SuitState(Moby *self, int status);
extern void FinalBossFightController_PrepareCurrentSuitForActivation__FP4Moby(Moby *self);
extern int FinalBossFightController_GetCurrentSuit__FP4Moby(Moby *self);
extern const char D_L30_002951A8[];
extern const char D_L30_002951C0[];
extern const char D_L30_002951E0[];

#define SHOW_HELP(text, id) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

static __inline__ float RandomFloat(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

int FinalBossFightController_PrepareNextSuit__FP4Moby(Moby *self)
{
    BossFightState *state = self->state;
    BossFightParams *params = self->params;

    if (state->phase < 3) {
        switch (state->phase) {
        case 0:
            if (!HUDHELP_WasShown__Fi(-0x1C7)) {
                SHOW_HELP(D_L30_002951A8, -0x1C7);
            }
            state->suit = 0;
            state->phase++;
            break;
        case 1:
            if (Klunk_GetCurrentHPPercent__FP4Moby(params->klunk.moby) <= 0.95f) {
                if (!HUDHELP_WasShown__Fi(-0x1C8)) {
                    SHOW_HELP(D_L30_002951C0, -0x1C8);
                }
                state->suit = 1;
                state->phase++;
            }
            break;
        case 2:
            if (Klunk_GetCurrentHPPercent__FP4Moby(params->klunk.moby) <= 0.5f) {
                if (!HUDHELP_WasShown__Fi(-0x1C9)) {
                    SHOW_HELP(D_L30_002951E0, -0x1C9);
                }
                state->suit = 2;
                state->phase++;
            } else if (state->suit == 1) {
                state->suit = 0;
            } else {
                state->suit = 1;
            }
            break;
        }
    } else {
        int first = RandomFloat() * 3.0f;
        int suit = first;
        int found = -1;

        do {
            if (state->suits[suit].status == 0) {
                found = suit;
                break;
            }
            suit++;
            if (suit >= 3) {
                suit = 0;
            }
        } while (suit != first);

        if (found == -1) {
            found = first;
            if (state->suit == found) {
                found++;
                if (found >= 3) {
                    found = 0;
                }
            }
        }
        state->suit = found;
    }
    FinalBossFightController_SetSuitStatus__FP4Moby9SuitState(self, 3);
    FinalBossFightController_PrepareCurrentSuitForActivation__FP4Moby(self);
    return FinalBossFightController_GetCurrentSuit__FP4Moby(self);
}
