/* func_L11_10B118 -- 200 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Offers to get in while the player stands in the trigger, and starts the change
 * of player when the button is pressed.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby Moby;

typedef struct SwitchParams {
    Moby *first;                    /* 0x00 */
    Moby *second;                   /* 0x04 */
    const void *trigger;            /* 0x08 */
} SwitchParams;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    SwitchParams *params;           /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
};

typedef struct GadgetState {
    char pad_00[0x44];
    int mode;                       /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x2A4];
    unsigned int targetIndex;       /* 0x2A4 */
    char pad_2A8[0x2CC];
    GadgetState *gadgets;           /* 0x574 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern char *GetStr__Fi(int id);
extern void HUD_PromptShow__FiPcN21i(int slot, char *text, int a, int b, int c);
extern unsigned int CONTROLLER_GetButtonsPressed__FUi(unsigned int pad);
extern void SCRNQUICKSEL_RefreshNoQuickSelect__FUi(unsigned int mode);

static __inline__ int IsInMode(const GadgetState *gadgets, int mode)
{
    return gadgets->mode == mode;
}

void func_L11_10B118(Moby *self)
{
    SwitchParams *params = self->params;

    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(
            params->trigger, ENEMYTARGET_GetTargetPos__FUi(g_pActivePlayer->targetIndex))) {
        HUD_PromptShow__FiPcN21i(0, GetStr__Fi(1809), 0, 0, 0);
        if (CONTROLLER_GetButtonsPressed__FUi(2) & 0x200) {
            self->mode = 1;
            self->timer = 25.0f;
            SCRNQUICKSEL_RefreshNoQuickSelect__FUi(0x3C);
        }
    } else if (IsInMode(g_pActivePlayer->gadgets, 1)) {
        self->mode = 4;
    }
}
