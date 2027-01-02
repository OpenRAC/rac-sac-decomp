/* OperaTicketManager_Update__FP4Mobyf -- 488 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the ticket counter of the opera: ends a chain of kills after a second and pays
 * its bonus, advances the text timers, queues the HUD text and shows the message for
 * the first 150000 points once.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct TicketState {
    float chainTime;                /* 0x00 */
    int chainKills;                 /* 0x04 */
    int chainPoints;                /* 0x08 */
    float field_0C;                 /* 0x0C */
    float field_10;                 /* 0x10 */
    char pad_14[8];
    float field_1C;                 /* 0x1C */
} TicketState;

typedef struct Moby {
    char pad_00[0x58];
    TicketState *state;             /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct tCALLBACKQUEUE_DATA tCALLBACKQUEUE_DATA;

extern float D_L18_0021450C;
extern int D_L18_002144F8;
extern unsigned char D_L18_002B8CAE;
extern const char D_L18_0024D198[]; /* "%s x%i  %+i" */
extern VEC3 g_zeroVec3;
extern PLAYER *g_pActivePlayer;
extern tCALLBACKQUEUE_DATA HUD_CallbackQuePostRender;

extern char *GetStr__Fi(int id);
extern int sprintf(char *out, const char *format, ...);
extern int OperaTicketManager_AwardPoints__Fib(int points, int chain);
extern void OperaTicketManager_AddFloatingText__FPCcPC4VEC3UiP4Moby(const char *text,
                                                                    const VEC3 *offset,
                                                                    unsigned int color,
                                                                    Moby *target);
extern void OperaTicketManager_ResetMonsterKill__Fv(void);
extern void OperaTicketManager_DrawHUDText__FPv(void *data);
extern void CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(tCALLBACKQUEUE_DATA *queue,
                                                                  void (*callback)(void *),
                                                                  void *data);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int flag, unsigned char value, unsigned char bit);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);

void OperaTicketManager_Update__FP4Mobyf(Moby *self, float dt)
{
    TicketState *state = self->state;

    D_L18_0021450C -= 1.0f / 25.0f;
    if (D_L18_0021450C < 0.0f)
        D_L18_0021450C = 0.0f;
    state->chainTime += 1.0f / 25.0f;
    if (state->chainTime >= 1.0f) {
        if (state->chainKills >= 7) {
            VEC3 offset;
            char text[64];
            int points = OperaTicketManager_AwardPoints__Fib(state->chainPoints * 3.0f, 0);

            offset.x = g_zeroVec3.x;
            offset.y = g_zeroVec3.y + 3.0f;
            offset.z = g_zeroVec3.z;
            sprintf(text, D_L18_0024D198, GetStr__Fi(0x7CA), state->chainKills, points);
            OperaTicketManager_AddFloatingText__FPCcPC4VEC3UiP4Moby(text, &offset, 0xFFFF9999,
                                                                    g_pActivePlayer->moby);
        }
        OperaTicketManager_ResetMonsterKill__Fv();
    }
    state->field_0C += 1.0f / 25.0f;
    state->field_10 += 1.0f / 25.0f;
    state->field_1C += 1.0f / 25.0f;
    CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(
        &HUD_CallbackQuePostRender, OperaTicketManager_DrawHUDText__FPv, self);
    if (D_L18_002144F8 >= 150000 && !GLOBAL_GetFlagBit__FUiUc(0x1C, 6)) {
        HUD_oneLiner__FPCcUi(0, 0x765);
        GLOBAL_SetFlagBit__FUiUcUc(0x1C, 0xFF, 6);
        D_L18_002B8CAE = 0x40;
    }
}
