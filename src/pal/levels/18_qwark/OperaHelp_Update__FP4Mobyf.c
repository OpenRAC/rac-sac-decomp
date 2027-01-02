/* OperaHelp_Update__FP4Mobyf -- 896 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Repeats the help message that fits the current verse of the opera whenever
 * the player has gone without help for a while.
 */

typedef struct OperaHelpState {
    int verse;                              /* 0x00 */
    float idleTime;                         /* 0x04 */
    float moodTime;                         /* 0x08 */
    float powerupTime;                      /* 0x0C */
} OperaHelpState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[5];
    unsigned short unk_4C;                  /* 0x4C */
    char pad_4E[0xA];
    OperaHelpState *state;                  /* 0x58 */
    char pad_5C[0x14];
    float timer;                            /* 0x70 */
} Moby;

extern int OperaController_GetCurrentVerse__Fv(void);
extern Moby *OperaController_GetInstance__Fv(void);
extern Moby *OperaPowerup_GetType__Fv(void);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern unsigned char D_L18_0021424C;        /* the sea god was kissed */
extern unsigned char D_L18_0021424D;        /* the sea god is in the mood */

#define FRAME_TIME (1.0f / 25.0f)

/* Shows a help message again even when it was shown before. */
static __inline__ void RepeatHelp(int id)
{
    HUDHELP_ForgetHelpWasShown__Fi(id);
    HUDHELP_showHelp__FPCciUibT3(0, id, 0xFFFFFFFF, 1, 0);
}

void OperaHelp_Update__FP4Mobyf(Moby *self, float dt)
{
    OperaHelpState *state = self->state;
    int verse = OperaController_GetCurrentVerse__Fv();

    if (verse != state->verse) {
        state->idleTime = 0.0f;
        self->timer = 0.0f;
        self->phase = 0;
    }
    if (OperaController_GetInstance__Fv()->mode != 3) {
        return;
    }
    switch (verse) {
    case 0:
        if (!HUDHELP_IsHelpShowing__Fv()) {
            self->timer -= FRAME_TIME;
            state->idleTime += FRAME_TIME;
            if (self->timer <= 0.0f) {
                RepeatHelp(-0x97);
                self->timer = 15.0f;
            }
        }
        break;
    case 1:
        if (!HUDHELP_IsHelpShowing__Fv()) {
            self->timer -= FRAME_TIME;
            if (self->timer <= 0.0f) {
                RepeatHelp(-0x99);
                self->timer = 15.0f;
            }
        }
        break;
    case 2:
        if (!HUDHELP_IsHelpShowing__Fv()) {
            self->timer -= FRAME_TIME;
            if (self->timer <= 0.0f) {
                RepeatHelp(-0x9A);
                self->timer = 15.0f;
            }
            if (OperaPowerup_GetType__Fv()->unk_4C != 0) {
                state->powerupTime += FRAME_TIME;
                if (state->powerupTime >= 10.0f) {
                    RepeatHelp(-0x9B);
                    state->powerupTime = 0.0f;
                }
            }
        }
        break;
    case 4:
        if (!HUDHELP_IsHelpShowing__Fv()) {
            if (self->phase == 0) {
                RepeatHelp(-0x9C);
                self->phase = 1;
            } else if (self->phase == 1) {
                self->timer += FRAME_TIME;
                if (self->timer >= 15.0f) {
                    RepeatHelp(-0x9E);
                    self->phase = 2;
                }
            }
        }
        if (!D_L18_0021424C && D_L18_0021424D) {
            state->moodTime += FRAME_TIME;
            if (state->moodTime >= 15.0f) {
                RepeatHelp(-0x9D);
                state->moodTime = 0.0f;
            }
        }
        break;
    }
    state->verse = verse;
}
