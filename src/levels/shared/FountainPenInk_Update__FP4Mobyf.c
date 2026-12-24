/* FountainPenInk_Update__FP4Mobyf -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts down until the ink reaches its target, then tells the target it was hit,
 * sometimes shows a help text, rewards the player and removes the ink.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                           /* 0x30 */
    char pad_3C[0x1C];
    void *state;                        /* 0x58 */
    char pad_5C[0x14];
    float timer;                        /* 0x70 */
} Moby;

typedef struct FountainPenTargetVTable {
    int (*isValid)(Moby *moby);                                         /* 0x00 */
    void (*onHit)(Moby *moby);                                          /* 0x04 */
    void (*getPos)(Moby *moby, VEC3 *out, const VEC3 *from, float speed); /* 0x08 */
} FountainPenTargetVTable;

typedef struct FountainPenInkState {
    Moby *target;                       /* 0x00 */
} FountainPenInkState;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern const SOUND_ASSET_HANDLE D_L01_003ACE60;     /* sound of the hit */

extern const FountainPenTargetVTable *FoutainPenTarget_GetVTable__FP4Moby(Moby *moby);
extern int FoutainPen_IsTargetThisType__FP4Moby21FountainPenTargetType(Moby *moby, int targetType);
extern int HUDHELP_IsHelpShowing__Fv(void);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a, int b);
extern void CLANKSTEALTH_GiveStealthCompletion__FP4Mobyf(Moby *moby, float amount);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound,
    const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern int rand(void);

#define TARGET_LIGHT 4
#define HELP_AGENT_CLANK -390
#define HELP_LIGHTS_OUT -392

#define SHOW_HELP(text, id) \
    do { HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); } while (0)

static __inline__ float RandFloat(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

void FountainPenInk_Update__FP4Mobyf(Moby *self, float dt)
{
    FountainPenInkState *state = self->state;

    self->timer -= 1.0f;
    if (self->timer <= 0.0f) {
        FoutainPenTarget_GetVTable__FP4Moby(state->target)->onHit(state->target);
        if (!HUDHELP_IsHelpShowing__Fv() && RandFloat() < 0.1f) {
            if (!HUDHELP_WasShown__Fi(HELP_AGENT_CLANK)) {
                SHOW_HELP("ht_pen_agent_clank", HELP_AGENT_CLANK);
            } else if (FoutainPen_IsTargetThisType__FP4Moby21FountainPenTargetType(state->target, TARGET_LIGHT)) {
                HUDHELP_ForgetHelpWasShown__Fi(HELP_LIGHTS_OUT);
                SHOW_HELP("ht_pen_lights_out", HELP_LIGHTS_OUT);
            }
        }
        CLANKSTEALTH_GiveStealthCompletion__FP4Mobyf(state->target, 0.1f);
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L01_003ACE60, &state->target->pos,
            1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
}
