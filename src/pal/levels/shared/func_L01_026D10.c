/* func_L01_026D10 -- 308 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the wait before a level change: fades out when the delay ends and, once the screen
 * is dark and the memory card is idle, hands over the next level. Returns 1 when it is done.
 */

typedef struct MemCardManager {
    char pad_000[0x3C0];
    int state;                  /* 0x3C0 */
    char pad_3C4[0x340];
    int busy;                   /* 0x704 */
} MemCardManager;

typedef struct MemCardManagerRef { MemCardManager *instance; } MemCardManagerRef;

typedef struct McpGlobals {
    char pad_00[4];
    int nextLevel;              /* 0x04 */
} McpGlobals;

typedef struct McpGlobalsRef { McpGlobals *instance; } McpGlobalsRef;

typedef struct GlobalVars {
    char pad_0000[0xF755];
    unsigned char field_F755;   /* 0xF755 */
} GlobalVars;

typedef struct GlobalVarsRef { GlobalVars *instance; } GlobalVarsRef;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;
extern McpGlobalsRef g_pMcpGlobals;
extern GlobalVarsRef pGV;
extern int D_L01_0024D658;
extern int D_L01_0024D61C;
extern unsigned char D_L01_0024D628;

extern void CONTROLLER_ForcedContextRefresh__FUi(unsigned int context);
extern void FADEOVERLAY_Update__Fv(void);
extern void FADEOVERLAY_Refresh__FUiUcUcUcb(unsigned int color, unsigned char alpha, unsigned char layer, unsigned char frames, int force);
extern int FADEOVERLAY_IsAtFinalUpAlpha__Fv(void);
extern void CONTROLLER_Update__Fv(void);
extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern void HUDDIAG_Update__FUi(unsigned int value);

static __inline__ int CountDown(int *timer)
{
    int done = 0;

    if (--*timer < 0) {
        *timer = -1;
        done = 1;
    }
    return done;
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsIdle(const MemCardManager *self)
{
    Bool idle;

    idle.value = self->busy == 0 && self->state < 3;
    return idle;
}

int func_L01_026D10(void)
{
    CONTROLLER_ForcedContextRefresh__FUi(0x200);
    FADEOVERLAY_Update__Fv();
    if (CountDown(&D_L01_0024D658)) {
        FADEOVERLAY_Refresh__FUiUcUcUcb(0xFF000000, 0x20, 0x20, 2, 0);
        if (FADEOVERLAY_IsAtFinalUpAlpha__Fv() && IsIdle(_14MemCardManager$s_singletonInstance.instance).value) {
            if (!D_L01_0024D628) {
                D_L01_0024D628 = 1;
                g_pMcpGlobals.instance->nextLevel = D_L01_0024D61C;
                D_L01_0024D61C = -1;
                pGV.instance->field_F755 = 0;
            }
            return 1;
        }
    }
    if (!IsIdle(_14MemCardManager$s_singletonInstance.instance).value) {
        CONTROLLER_Update__Fv();
        HUDDIAG_Update__FUi(CONTROLLER_GetButtonsPressedWithAnalog__FUi(1));
    }
    return 0;
}
