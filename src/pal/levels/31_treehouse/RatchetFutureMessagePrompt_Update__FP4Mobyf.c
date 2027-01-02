/* RatchetFutureMessagePrompt_Update__FP4Mobyf -- 256 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Offers a prompt while the player stands inside the trigger; once it is
 * accepted, shows a message box until that is confirmed.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Trigger Trigger;

typedef struct PLAYER {
    char pad_00[0x30];          /* 0x00 */
    VEC3 pos;                   /* 0x30 */
} PLAYER;

typedef struct PromptParams {
    Trigger *trigger;           /* 0x00 */
} PromptParams;

typedef struct Moby {
    char pad_00[0x45];          /* 0x00 */
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];           /* 0x46 */
    PromptParams *params;       /* 0x54 */
} Moby;

extern PLAYER *g_pActivePlayer;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern char *GetStr__Fi(int id);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void HUD_PromptShow__FiPcN21i(int type, char *text1, char *text2, char *text3, int flags);
extern int HUD_PromptGetLastInput__FPCc(const char *text);
extern void HUDDIAG_Show__FUiPcN21(unsigned int type, char *text1, char *text2, char *text3);
extern int HUDDIAG_GetLastInput__Fv(void);

void RatchetFutureMessagePrompt_Update__FP4Mobyf(Moby *moby, float dt)
{
    PromptParams *params = moby->params;

    switch (moby->mode) {
    case 0:
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->pos)) {
            char *text = GetStr__Fi(0x7AE);

            HUD_PromptShow__FiPcN21i(2, text, 0, 0, 0);
            if (HUD_PromptGetLastInput__FPCc(text) == 1) {
                moby->mode = 1;
                CONTROLLER_SetActiveContext__FUi(0x200);
            }
        }
        break;
    case 1:
        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xA5A), GetStr__Fi(0x71F), 0);
        if (HUDDIAG_GetLastInput__Fv() == 1) {
            moby->mode = 0;
            CONTROLLER_SetActiveContext__FUi(2);
        }
        break;
    }
}
