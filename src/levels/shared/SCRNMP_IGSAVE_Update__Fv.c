/* SCRNMP_IGSAVE_Update__Fv -- 920 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the in-game save screen: waits for the memory card, answers the dialog
 * on show according to the pending save step, or starts the next step.
 * When the player accepts, steps 6, 2 and 5 do the same thing, and so do steps 7 and 10;
 * the retail code tests them separately, in the order 6, 2, 7, 5, 10. It also tests twice
 * whether a dialog is on show and closes the dialog twice when step 7 is cancelled.
 * One query of the pressed buttons is made without using its result.
 */

typedef struct GlobalVars {
    char pad_00[0xECC];
    int levelId;                    /* 0xECC */
} GlobalVars;

extern GlobalVars *pGV;
extern int D_L01_002630F8;

extern unsigned int CONTROLLER_GetButtonsPressedWithAnalog__FUi(unsigned int port);
extern int HUDPROMQ_IsShowing__Fv(void);
extern int MEMCARDCLIENT_MemcardIsBusy__Fb(int wait);
extern int MEMCARDCLIENT_GetLastOperation__Fv(void);
extern int MEMCARDCLIENT_IsMemcardInserted__Fb(int wait);
extern int MEMCARDCLIENT_RequestAutoSave__Fib(int levelId, int force);
extern int HUDDIAG_IsShowing__Fv(void);
extern int HUDDIAG_GetLastType__Fv(void);
extern unsigned int HUDDIAG_GetLastInput__Fv(void);
extern void HUDDIAG_Terminate__Fb(int flag);
extern void HUDDIAG_ShowFor__FUi(unsigned int frames);
extern int HUDSOUND_Play__F9eHUDSOUND(int sound);
extern void SCRNMP_IGSAVE_ShowAutoSavePrompt__Fv(void);
extern void SCRNMP_IGSAVE_NoCardRetryLastCommand__Fv(void);
extern void SCRNMP_IGSAVE_EndMemcardProcessing__Fv(void);
extern void SCRNMP_IGSAVE_AskRetrySave__Fv(void);
extern void SCRNMP_IGSAVE_CardRetrySaveAfterAS_Failed__Fv(void);
extern void SCRNMP_IGSAVE_AskToDelete__Fv(void);
extern void SCRNMP_IGSAVE_ShowRetryLastFailedCommand__Fv(void);
extern void SCRNMP_SetState_Save__Fv(void);
extern void SCRNMP_SetState_AutoSave__Fv(void);
extern void SCRNMP_SetState_ListDelete__Fv(void);

/* A C++ bool, returned as one byte. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ int IsOtherOperation(int operation)
{
    return MEMCARDCLIENT_GetLastOperation__Fv() != operation;
}

static __inline__ Bool IsCardBusy(void)
{
    Bool busy;

    busy.value = 0;
    if (MEMCARDCLIENT_MemcardIsBusy__Fb(1) && IsOtherOperation(1) && IsOtherOperation(2))
        busy.value = IsOtherOperation(8);
    return busy;
}

void SCRNMP_IGSAVE_Update__Fv(void)
{
    unsigned char busy;

    CONTROLLER_GetButtonsPressedWithAnalog__FUi(0x16C4);
    if (HUDPROMQ_IsShowing__Fv())
        return;
    busy = IsCardBusy().value;
    if (busy)
        return;

    if (HUDDIAG_IsShowing__Fv() && HUDDIAG_GetLastType__Fv() == 0) {
        if (MEMCARDCLIENT_MemcardIsBusy__Fb(1) && MEMCARDCLIENT_GetLastOperation__Fv() == 1)
            SCRNMP_IGSAVE_ShowAutoSavePrompt__Fv();
    } else if (HUDDIAG_IsShowing__Fv() && HUDDIAG_GetLastType__Fv() != 0) {
        unsigned int input = HUDDIAG_GetLastInput__Fv();

        if (!MEMCARDCLIENT_IsMemcardInserted__Fb(0)) {
            SCRNMP_IGSAVE_NoCardRetryLastCommand__Fv();
            switch (input) {
            case 2:
                HUDDIAG_Terminate__Fb(0);
                HUDSOUND_Play__F9eHUDSOUND(1);
                SCRNMP_IGSAVE_EndMemcardProcessing__Fv();
                break;
            case 1:
                HUDDIAG_Terminate__Fb(0);
                D_L01_002630F8 = 3;
                break;
            case 0:
            default:
                HUDDIAG_ShowFor__FUi(10);
                break;
            }
        } else {
            switch (input) {
            case 2:
                HUDDIAG_Terminate__Fb(0);
                HUDSOUND_Play__F9eHUDSOUND(1);
                if (D_L01_002630F8 == 7) {
                    HUDDIAG_Terminate__Fb(0);
                    SCRNMP_IGSAVE_AskRetrySave__Fv();
                    D_L01_002630F8 = 6;
                } else {
                    SCRNMP_IGSAVE_EndMemcardProcessing__Fv();
                }
                break;
            case 1:
                if (D_L01_002630F8 == 6 || D_L01_002630F8 == 2) {
                    HUDDIAG_Terminate__Fb(0);
                    SCRNMP_SetState_Save__Fv();
                } else if (D_L01_002630F8 == 7) {
                    HUDDIAG_Terminate__Fb(0);
                    D_L01_002630F8 = 8;
                } else if (D_L01_002630F8 == 5) {
                    HUDDIAG_Terminate__Fb(0);
                    SCRNMP_SetState_Save__Fv();
                } else if (D_L01_002630F8 == 10) {
                    HUDDIAG_Terminate__Fb(0);
                    D_L01_002630F8 = 8;
                }
                break;
            case 0:
            default:
                HUDDIAG_ShowFor__FUi(10);
                break;
            }
        }
    } else {
        switch (D_L01_002630F8) {
        case 0:
            if (MEMCARDCLIENT_IsMemcardInserted__Fb(0)) {
                if (MEMCARDCLIENT_RequestAutoSave__Fib(pGV->levelId, 0)) {
                    SCRNMP_IGSAVE_ShowAutoSavePrompt__Fv();
                    SCRNMP_SetState_AutoSave__Fv();
                } else {
                    D_L01_002630F8 = 2;
                }
            } else {
                D_L01_002630F8 = 3;
            }
            break;
        case 1:
            if (MEMCARDCLIENT_MemcardIsBusy__Fb(1)) {
                SCRNMP_IGSAVE_ShowAutoSavePrompt__Fv();
            } else if (!MEMCARDCLIENT_IsMemcardInserted__Fb(0)) {
                SCRNMP_IGSAVE_NoCardRetryLastCommand__Fv();
                D_L01_002630F8 = 2;
            }
            break;
        case 2:
            SCRNMP_IGSAVE_CardRetrySaveAfterAS_Failed__Fv();
            break;
        case 3:
            SCRNMP_SetState_Save__Fv();
            break;
        case 4:
            if (!MEMCARDCLIENT_MemcardIsBusy__Fb(1) && !MEMCARDCLIENT_IsMemcardInserted__Fb(0)) {
                SCRNMP_IGSAVE_NoCardRetryLastCommand__Fv();
                D_L01_002630F8 = 5;
            }
            break;
        case 7:
            SCRNMP_IGSAVE_AskToDelete__Fv();
            break;
        case 8:
            SCRNMP_SetState_ListDelete__Fv();
            break;
        case 9:
            if (!MEMCARDCLIENT_MemcardIsBusy__Fb(1) && !MEMCARDCLIENT_IsMemcardInserted__Fb(0)) {
                SCRNMP_IGSAVE_NoCardRetryLastCommand__Fv();
                D_L01_002630F8 = 10;
            }
            break;
        case 5:
        case 10:
            SCRNMP_IGSAVE_ShowRetryLastFailedCommand__Fv();
            break;
        case 6:
        default:
            SCRNMP_IGSAVE_EndMemcardProcessing__Fv();
            break;
        }
    }
}
