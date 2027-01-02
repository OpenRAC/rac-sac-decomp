/* lvl10HelpTextManager_Update__FP4Mobyf -- 664 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows the base's help messages while the player stands in their triggers and awards
 * the level's three skill points.
 */

typedef struct TriggerLink {
    void *trigger;
} TriggerLink;

typedef struct HelpTextParams {
    TriggerLink floorTrigger;       /* 0x00 */
    TriggerLink skillPointTrigger;  /* 0x04 */
    TriggerLink fishTrigger;        /* 0x08 */
    TriggerLink gasTanksTrigger;    /* 0x0C */
    TriggerLink minesTrigger;       /* 0x10 */
    TriggerLink monocleTrigger;     /* 0x14 */
} HelpTextParams;

typedef struct HelpTextState {
    unsigned char skillPointFailedA; /* 0x00 */
    unsigned char skillPointFailedB; /* 0x01 */
    unsigned char skillPointFailedC; /* 0x02 */
} HelpTextState;

typedef struct Moby {
    char pad_00[0x54];
    HelpTextParams *params;         /* 0x54 */
    HelpTextState *state;           /* 0x58 */
} Moby;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern unsigned char g_skillPointTempData[];
extern unsigned int D_L29_0027F20C;
extern const char D_L29_002BCC10[]; /* "cl_base_electric_floor" */
extern const char D_L29_002BCC28[]; /* "ht_fish" */
extern const char D_L29_002BCC30[]; /* "ht_gas_tanks" */
extern const char D_L29_002BCC40[]; /* "ht_platform_mines" */
extern const char D_L29_002BCC58[]; /* "ht_holo_monocle_base" */

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern int Alert_IsPlayerEngaged__Fv(void);

/* Help message whose text is built into the level. */
#define SHOW_TEXT(text, id)                                                             \
    do {                                                                                \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 1, 0);                       \
    } while (0)

void lvl10HelpTextManager_Update__FP4Mobyf(Moby *self, float dt)
{
    HelpTextParams *params = self->params;
    HelpTextState *state = self->state;
    VEC3 *playerPos = &g_pActivePlayer->pos;

    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->floorTrigger.trigger, playerPos))
        SHOW_TEXT(D_L29_002BCC10, -178);
    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->fishTrigger.trigger, playerPos))
        SHOW_TEXT(D_L29_002BCC28, -219);
    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->gasTanksTrigger.trigger, playerPos))
        SHOW_TEXT(D_L29_002BCC30, -220);
    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->minesTrigger.trigger, playerPos))
        SHOW_TEXT(D_L29_002BCC40, -221);
    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->monocleTrigger.trigger, playerPos))
        SHOW_TEXT(D_L29_002BCC58, -222);

    if (g_skillPointTempData[0xC] > 0 && g_skillPointTempData[0xC] < 0x40 &&
        g_skillPointTempData[8] >= D_L29_0027F20C) {
        HUD_oneLiner__FPCcUi(0, 0x765);
        GLOBAL_SetFlagBit__FUiUcUc(0x1F, 0xFF, 4);
        g_skillPointTempData[0xC] = 0x40;
    }
    if (g_skillPointTempData[0xC] == 0x80)
        state->skillPointFailedA = 1;
    if (g_skillPointTempData[0xD] > 0 && g_skillPointTempData[0xD] < 0x40 &&
        TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->skillPointTrigger.trigger, playerPos)) {
        HUD_oneLiner__FPCcUi(0, 0x765);
        GLOBAL_SetFlagBit__FUiUcUc(0x1F, 0xFF, 5);
        g_skillPointTempData[0xD] = 0x40;
    }
    if (g_skillPointTempData[0xD] == 0x80)
        state->skillPointFailedB = 1;
    if (g_skillPointTempData[0xE] > 0 && g_skillPointTempData[0xE] < 0x40) {
        if (Alert_IsPlayerEngaged__Fv()) {
            g_skillPointTempData[0xE] = 0x80;
        } else if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->skillPointTrigger.trigger, playerPos)) {
            HUD_oneLiner__FPCcUi(0, 0x765);
            GLOBAL_SetFlagBit__FUiUcUc(0x1F, 0xFF, 6);
            g_skillPointTempData[0xE] = 0x40;
        }
    }
    if (g_skillPointTempData[0xE] == 0x80)
        state->skillPointFailedC = 1;
}
