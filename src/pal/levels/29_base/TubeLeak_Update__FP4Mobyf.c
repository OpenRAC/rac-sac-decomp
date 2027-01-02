/* TubeLeak_Update__FP4Mobyf -- 748 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the leak: every two seconds the next linked tube cracks, then the
 * tube bursts and the water rises and lifts the player, stopping the alarm
 * after four seconds. The leaking water and its glow card are drawn in both
 * the running and the finished mode.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

struct Moby;

typedef struct TubeLeakParams {
    char pad_00[0x8];
    struct Moby *tubes[3];      /* 0x08 */
} TubeLeakParams;

typedef struct TubeLeakState {
    char pad_00[0x18];
    unsigned int alarmSound;    /* 0x18 */
    unsigned int burstSound;    /* 0x1C */
    char pad_20[0x10];
    VEC3 glowPos;               /* 0x30 */
} TubeLeakState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                    /* 0x20 */
    char pad_2C[0x19];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    TubeLeakParams *params;     /* 0x54 */
    TubeLeakState *state;       /* 0x58 */
    char pad_5C[0x14];
    float timer;                /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x34];
    float height;               /* 0x034 */
    char pad_038[0x228];
    Moby *moby;                 /* 0x260 */
} PLAYER;

typedef struct PlayerHolder { PLAYER *p; } PlayerHolder;

extern PlayerHolder g_pActivePlayer;
extern int G_invalidSoundHandle;
extern SOUND_ASSET_HANDLE D_L29_003C4F98;
extern int D_L29_003397E4;

extern void TubeLeak_Crack__FP4Moby(Moby *self);
extern void TubeLeak_Burst__FP4Moby(Moby *self);
extern void TubeLeak_DrawWaterFill__FP4Mobyf(Moby *self, float time);
extern void TubeLeak_DrawWaterTop__FP4Mobyf(Moby *self, float time);
extern void TubeLeak_UpdateWater__FP4Moby(Moby *self);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern void DRAW_DeferDrawCardWithNormal__FPC4VEC3T0UiffUi(const VEC3 *pos, const VEC3 *normal, unsigned int material, float width, float height, unsigned int color);

static __inline__ void DrawGlow(Moby *self, TubeLeakState *state)
{
    unsigned int mat = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0xE, D_L29_003397E4, 0, 0, 1, 1, 0, 1, 0, 0);

    DRAW_DeferDrawCardWithNormal__FPC4VEC3T0UiffUi(&state->glowPos, &self->up, mat, 0.5f, 0.5f, 0xFF555555);
}

void TubeLeak_Update__FP4Mobyf(Moby *self, float dt)
{
    TubeLeakParams *params = self->params;
    TubeLeakState *state = self->state;

    if (self->mode == 1) {
        self->timer += 1.0f / 25.0f;
        if (self->phase == 0) {
            if (self->timer > 2.0f) {
                if (params->tubes[0] != 0) {
                    TubeLeak_Crack__FP4Moby(params->tubes[0]);
                }
                self->timer = 0.0f;
                self->phase++;
            }
        } else if (self->phase < 3) {
            if (self->timer > 2.0f) {
                if (params->tubes[self->phase] != 0) {
                    TubeLeak_Crack__FP4Moby(params->tubes[self->phase]);
                }
                self->timer = 0.0f;
                self->phase++;
            }
        } else if (self->phase == 3) {
            if (self->timer > 4.0f) {
                TubeLeak_Burst__FP4Moby(self);
                self->timer = 0.0f;
                self->phase++;
            }
        } else {
            PLAYER *player = g_pActivePlayer.p;

            if (MOBY_GetMobyAnimTime__FPC4Moby(player->moby) <= 4.0f * (1.0f / 25.0f)) {
                player->height += 3.1f * (1.0f / 25.0f);
            } else {
                player->height += 0.2f * (1.0f / 25.0f);
            }
            TubeLeak_DrawWaterFill__FP4Mobyf(self, self->timer);
            TubeLeak_DrawWaterTop__FP4Mobyf(self, self->timer);
            if (state->alarmSound != G_invalidSoundHandle && self->timer > 4.0f) {
                MOBY_StopSound__FUi(state->alarmSound);
                state->alarmSound = G_invalidSoundHandle;
                state->burstSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(g_pActivePlayer.p->moby, &D_L29_003C4F98, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            }
        }
        TubeLeak_UpdateWater__FP4Moby(self);
        DrawGlow(self, state);
    } else if (self->mode == 3) {
        TubeLeak_UpdateWater__FP4Moby(self);
        DrawGlow(self, state);
    }
}
