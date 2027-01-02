/* GadgetBotScanner_Update__FP4Mobyf -- 996 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the scanner that checks a gadget bot: waits for the bot to stand in front
 * of it, scans it for two seconds, then shows whether it passed. After three
 * refusals it explains the scanner, unless level 21 is already open.
 * The handles of the pass and fail sounds are not kept.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct ScannerState {
    char pad_00[0xC];
    float timer;                    /* 0x0C */
    int unk_10;
    unsigned int sound;             /* 0x14 */
    unsigned char unk_18;
    unsigned char passed;           /* 0x19 */
} ScannerState;

typedef struct Moby {
    VEC3 right;     float unk_0C;
    VEC3 up;        float unk_1C;   /* 0x10 */
    VEC3 forward;   float unk_2C;   /* 0x20 */
    VEC3 pos;       float unk_3C;   /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    ScannerState *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

struct DRAW_RenderContext;
typedef void (*DrawCallback)(const struct DRAW_RenderContext *context, void *data);

extern unsigned int G_invalidSoundHandle;
extern unsigned int D_L20_00206AE8;
extern const char D_L20_0023C870[];

extern float sqrtf(float x);
extern Moby *GadgetBot_GetPlayer__Fv(void);
extern int GadgetBot_GoToScanner__FP4MobyT0(Moby *bot, Moby *scanner);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern unsigned int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float f0, float f1, int flag, float f2, float f3, float f4);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int now);
extern void GadgetBotScanner_DrawEffect__FPC18DRAW_RenderContextPv(const struct DRAW_RenderContext *context, void *data);
extern void DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(DrawCallback callback, void *data, unsigned int layer);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int slot, char *text, char *text2, char *text3, int flags);
extern int GLOBALVARS_CanGoToLevel__FUi(unsigned int level);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

static __inline__ float DistSqXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = b->x - a->x;
    float dz = b->z - a->z;

    return dx * dx + dz * dz;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(VEC3 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lenSq < 9.53674316e-07f)) {
        float len = Sqrt(lenSq);
        float inv = 1.0f / len;

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

void GadgetBotScanner_Update__FP4Mobyf(Moby *moby, float dt)
{
    ScannerState *state = moby->state;
    Moby *player = GadgetBot_GetPlayer__Fv();

    if (moby->mode == 0) {
        if (player && DistSqXZ(&player->pos, &moby->pos) <= 0.7f * 0.7f) {
            VEC3 dir;

            Sub(&dir, &player->pos, &moby->pos);
            Normalize(&dir);
            if (Dot(&dir, &moby->forward) >= 0.5f) {
                if (GadgetBot_GoToScanner__FP4MobyT0(player, moby))
                    state->passed = 1;
                else
                    state->passed = 0;
                moby->mode = 1;
                state->timer = 0.0f;
            }
        }
    } else if (moby->mode == 1) {
        if (!SOUND_IsHandleValid__FUi(state->sound))
            state->sound = SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x2068BA9F, &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        DRAW_AddPreRenderCallback__FPFPC18DRAW_RenderContextPv_vPvUi(GadgetBotScanner_DrawEffect__FPC18DRAW_RenderContextPv, moby, 0);
        state->timer += 1.0f / 25.0f;
        if (state->timer >= 2.0f) {
            if (SOUND_IsHandleValid__FUi(state->sound)) {
                SOUND_StopPositionalSound__FUib(state->sound, 0);
                state->sound = G_invalidSoundHandle;
            }
            if (state->passed)
                SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x7F757E53, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            else
                SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x3DBFB447, 0, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
            state->timer = 0.0f;
            moby->mode = 2;
        }
    } else if (moby->mode == 2) {
        if (state->passed)
            HUD_PromptShow__FiPcN21i(0, GetStr__Fi(0x7B7), 0, 0, 0);
        else
            HUD_PromptShow__FiPcN21i(0, GetStr__Fi(0x7B6), 0, 0, 0);
        state->timer += 1.0f / 25.0f;
        if (state->timer >= 2.0f) {
            if (state->passed) {
                moby->flags |= 0x10;
            } else {
                D_L20_00206AE8++;
                if (D_L20_00206AE8 >= 3 && !GLOBALVARS_CanGoToLevel__FUi(0x15)) {
                    HUDHELP_ForgetHelpWasShown__Fi(-0x70);
                    HUDHELP_showHelp__FPCciUibT3(D_L20_0023C870, -0x70, 0xFFFFFFFF, 1, 0);
                    D_L20_00206AE8 = 0;
                }
                moby->mode = 0;
            }
        }
    }
}
