/* UpdateLogicsState__14MemCardManager -- 8808 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame state machine of the memory card manager: watches the card while
 * idle, and runs the check, format, create, load and save dialogs, starting
 * the card jobs and moving to the next state as they finish or fail.
 */

typedef struct GameMode {
    unsigned int mode;
    unsigned int previous;
    int argument;
} GameMode;

typedef struct ApeTime {
    int frame;                              /* 0x00 */
    float dt;                               /* 0x04 */
} ApeTime;

typedef struct GlobalVars {
    char pad_000[0xECC];
    int level;                              /* 0xECC */
} GlobalVars;

typedef struct McpGlobals {
    char pad_00000[0x18000];
    char pad_18000[0x1EBC];
    union {
        unsigned short half;
        int word;
    } saveSlot;                             /* 0x19EBC */
} McpGlobals;

/* A boolean kept in one byte. */
typedef struct Bool8 {
    unsigned char value;
} Bool8;

typedef struct MCMgrState {
    int state;
} MCMgrState;

typedef struct MCStateNode {
    int next;                               /* 0x00 */
    int previous;                           /* 0x04 */
    MCMgrState value;                       /* 0x08 */
    int pad_0C;
} MCStateNode;

typedef struct MCStateList {
    int unk_00;
    int unk_04;
    int head;                               /* 0x08 */
    int unk_0C;
    int count;                              /* 0x10 */
    int unk_14;
    int capacity;                           /* 0x18 */
    MCStateNode *entries;                   /* 0x1C */
    unsigned char owned;                    /* 0x20 */
} MCStateList;

typedef struct MCEntry {
    unsigned char b0;
    int w4, w8, wC;
} MCEntry;

typedef struct SaveData {
    unsigned int magic;                     /* 0x00 */
    char pad_04[0xA0];
    unsigned int checksum;                  /* 0xA4 */
    unsigned int endMagic;                  /* 0xA8 */
} SaveData;

/* Working data of the card check and menu states, one byte of flags. */
typedef struct MCMenuLogic {
    unsigned char newGame : 1;              /* 0x00 */
    unsigned char overwrite : 1;
} MCMenuLogic;

/* Working data of the autosave states. */
typedef struct MCSaveLogic {
    int unk_00;
    float angle;                            /* 0x04 */
    unsigned char autoSave;                 /* 0x08 */
} MCSaveLogic;

typedef struct MemCardManager {
    int unk_00;
    int cardType;                           /* 0x04 */
    int unk_08;
    struct {
        unsigned char present : 1;
        unsigned int f1 : 1;
        unsigned int f2 : 1;
        unsigned int f3 : 1;
        unsigned int f4 : 1;
        unsigned int f5 : 1;
        unsigned int f6 : 1;
        unsigned int f7 : 1;
        unsigned int f8 : 1;
        unsigned int f9 : 1;
        unsigned int rest : 22;
    } status;                               /* 0x0C */
    char pad_10[0x10];
    unsigned char b20, b21;
    char pad_22[2];
    MCEntry entry[4];                       /* 0x24 */
    char pad_64[0x70];
    int fileId[3];                          /* 0xD4 */
    unsigned char error;                    /* 0xE0 */
    char pad_E1[0x233];
    int field_314;
    int field_318;
    unsigned char idle;                     /* 0x31C */
    char baseName[0x23];                    /* 0x31D */
    int field_340;
    char pad_344[0x7C];
    int state;                              /* 0x3C0 */
    int failedState;                        /* 0x3C4 */
    char message[0x200];                    /* 0x3C8 */
    float timer;                            /* 0x5C8 */
    unsigned char finished;                 /* 0x5CC */
    unsigned char succeeded;                /* 0x5CD */
    union {
        MCSaveLogic save;
        char bytes[0x40];
    } logic;                                /* 0x5D0 */
    char pad_610[0xC0];
    unsigned char b6D0;
    void *background;                       /* 0x6D4 */
    void *panel;                            /* 0x6D8 */
    int gameMode;                           /* 0x6DC */
    int slot;                               /* 0x6E0 */
    SaveData *saveData;                     /* 0x6E4 */
    void *saveData2;                        /* 0x6E8 */
    int field_6EC;
    unsigned int checksum;                  /* 0x6F0 */
    MCStateList states;                     /* 0x6F4 */
    int savedMode, savedParam, savedContext;
    unsigned char idleFrames;               /* 0x724 */
    unsigned char b725;
} MemCardManager;

typedef struct MemCardManagerRef {
    MemCardManager *instance;
} MemCardManagerRef;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;
extern GlobalVars *pGV;
extern McpGlobals g_McpGlobals;

extern GameMode UPDATE_GetGameMode__Fv(void);
extern int UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(int mode);
extern void UPDATE_ChangeToLevel__Fib(int level, int now);
extern ApeTime *Inst__3Ape(void);
extern void *memset(void *dst, int value, unsigned int size);
extern const char *GetStr__Fi(int id);
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern char *Strncpy__9ApeStringPcPCci(char *dst, const char *src, int n);
extern void HUDDIAG_Show__FUiPcN21(unsigned int kind, const char *a, const char *b, const char *c);
extern int HUDDIAG_GetLastInput__Fv(void);
extern void HUDDIAG_Terminate__Fb(int flag);
extern void HUD_DrawIcon__FUissffUiUiUiUif(unsigned int icon, short x, short y, float scaleX, float scaleY,
                                           unsigned int c0, unsigned int c1, unsigned int c2, unsigned int c3,
                                           float angle);
extern void AddElement__t12ApeFixedList1Z10MCMgrStateRC10MCMgrState(MCStateList *self, const MCMgrState *value);
extern void RemoveFirstElement__t12ApeFixedList1Z10MCMgrState(MCStateList *self);
extern int JobStartMemCardNewGameCheck__14MemCardManager(MemCardManager *self);
extern int JobStartMemCardCheckInfo__14MemCardManagerbN31(MemCardManager *self, int a, int b, int c, int d);
extern int JobStartDelSaveFolderFile__14MemCardManageri(MemCardManager *self, int port);
extern int JobStartMemCardFormat__14MemCardManageri(MemCardManager *self, int port);
extern int JobStartReadSaveFile__14MemCardManagerPPvT1RUi(MemCardManager *self, void **a, void **b, unsigned int *checksum);
extern int JobStartCreateSaveSlotNonWait__14MemCardManageriPPvT2(MemCardManager *self, int slot, void **a, void **b);
extern int CreateIconSysFile__14MemCardManagerPCcb(MemCardManager *self, const char *name, int create);
extern int UpdateLoadSaveGameMenu__14MemCardManager18MCLoadSaveMenuModeRi(MemCardManager *self, int mode, int *choice);
extern unsigned int GetTotalOfClusterUseForSave__14MemCardManager(void);
extern void SetLogicsError__14MemCardManagerPCc(MemCardManager *self, const char *message);
extern void ResetSaveSlot__14MemCardManager(MemCardManager *self);
extern void AllocateSaveDataBuffer__14MemCardManager(MemCardManager *self);
extern void ReleaseSaveDataBuffer__14MemCardManager(MemCardManager *self);
extern void BeginMemCardGameMode__14MemCardManager(MemCardManager *self);
extern void EndMemCardGameMode__14MemCardManager(MemCardManager *self);

static __inline__ void SetState(MemCardManager *self, int state)
{
    self->timer = 0.0f;
    self->state = state;
}

static __inline__ void ClearError(void)
{
    _14MemCardManager$s_singletonInstance.instance->error = 0;
}

static __inline__ void SetError(void)
{
    SetLogicsError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.instance, 0);
}

static __inline__ MCMgrState *GetFirstState(MCStateList *list)
{
    return &list->entries[list->head].value;
}

static __inline__ void StartLogic(MemCardManager *self, int state)
{
    self->timer = 0.0f;
    self->finished = 0;
    self->state = state;
    self->succeeded = 1;
    memset(&self->logic, 0, sizeof(self->logic));
    ClearError();
}

static __inline__ void FinishLogic(MemCardManager *self, int succeeded)
{
    self->timer = 0.0f;
    self->state = 0;
    self->succeeded = succeeded;
    self->finished = 1;
    ResetSaveSlot__14MemCardManager(self);
    if (UPDATE_IsGameInThisMode__F14GAME_MODE_LIST(15)) {
        EndMemCardGameMode__14MemCardManager(self);
    }
}

static __inline__ unsigned char CheckError(MemCardManager *self, int errorState)
{
    if (self->error) {
        self->failedState = self->state;
        self->state = errorState;
        self->timer = 0.0f;
        return 1;
    }
    return 0;
}

static __inline__ void ForgetSlot(MemCardManager *self)
{
    if (self->slot != -1) {
        self->b725 = 1;
    }
    self->slot = -1;
}

/* A card answered the last check. */
static __inline__ unsigned char IsPresent(MemCardManager *self)
{
    return self->status.present;
}

static __inline__ unsigned char HasFlag1(MemCardManager *self)
{
    return self->status.f1;
}

static __inline__ unsigned char HasFlag2(MemCardManager *self)
{
    return self->status.f2;
}

static __inline__ unsigned char HasFlag3(MemCardManager *self)
{
    return self->status.f3;
}

static __inline__ unsigned char HasFlag4(MemCardManager *self)
{
    return self->status.f4;
}

static __inline__ unsigned char HasFlag5(MemCardManager *self)
{
    return self->status.f5;
}

static __inline__ unsigned char HasFlag6(MemCardManager *self)
{
    return self->status.f6;
}

static __inline__ unsigned char HasFlag8(MemCardManager *self)
{
    return self->status.f8;
}

static __inline__ unsigned char HasFlag9(MemCardManager *self)
{
    return self->status.f9;
}

static __inline__ unsigned char IsCardType1(MemCardManager *self)
{
    return self->cardType == 1;
}

static __inline__ unsigned char IsFolderBroken(MemCardManager *self)
{
    Bool8 broken;

    broken.value = 0;
    if (HasFlag3(self) || HasFlag4(self) || HasFlag5(self)) {
        broken.value = 1;
    }
    return broken.value;
}

static __inline__ unsigned char IsSaveReady(MemCardManager *self)
{
    Bool8 ready;

    ready.value = 0;
    if (IsCardType1(self) && HasFlag2(self) && !IsFolderBroken(self)) {
        ready.value = 1;
    }
    return ready.value;
}

static __inline__ unsigned char IsNewGame(MemCardManager *self)
{
    return ((MCMenuLogic *)self->logic.bytes)->newGame;
}

static __inline__ unsigned char IsOverwrite(MemCardManager *self)
{
    return ((MCMenuLogic *)self->logic.bytes)->overwrite;
}

static __inline__ void SetSaveRequest(int bit)
{
    g_McpGlobals.saveSlot.word = (g_McpGlobals.saveSlot.half | bit) << 16;
}

static __inline__ void FailSave(MemCardManager *self, MCSaveLogic *logic)
{
    if (logic->autoSave) {
        SetSaveRequest(2);
        FinishLogic(self, 0);
    } else {
        SetState(self, 0x24);
    }
}

/* Brings an angle into the range of one turn around zero. */
static __inline__ float WrapAngle(float angle)
{
    float half, turns;

    if (0.0f <= angle) {
        half = 3.1415927f;
    } else {
        half = -3.1415927f;
    }
    angle += half;
    turns = angle / 6.2831855f;
    turns = (int)turns * 6.2831855f;
    angle -= turns;
    return angle - half;
}

static __inline__ void DrawBusyIcon(MemCardManager *self, MCSaveLogic *logic)
{
    logic->angle += Inst__3Ape()->dt * 30.0f;
    if (self->panel != 0) {
        HUD_DrawIcon__FUissffUiUiUiUif(0x2C, 400, 230, 0.7f, 0.7f, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                                       WrapAngle(logic->angle * 3.1415927f / 180.0f));
    }
}

void UpdateLogicsState__14MemCardManager(MemCardManager *self)
{
    switch (self->state) {
    case 0: {
        MCStateList *states;

        if (UPDATE_GetGameMode__Fv().mode == 12) {
            return;
        }
        if (self->idleFrames < 5) {
            self->idleFrames++;
        }
        self->timer += Inst__3Ape()->dt;
        if (self->b725 && self->idleFrames >= 5) {
            self->b725 = 0;
            StartLogic(self, 0x26);
            return;
        }
        states = &self->states;
        if (states->count == 0) {
            self->timer += Inst__3Ape()->dt;
            if (self->timer > 0.9f && self->idleFrames >= 5) {
                self->timer = 0.0f;
                if (self->b6D0) {
                    MCMgrState next;

                    next.state = 1;
                    AddElement__t12ApeFixedList1Z10MCMgrStateRC10MCMgrState(states, &next);
                    return;
                }
            }
        } else {
            self->timer = 0.0f;
            StartLogic(self, GetFirstState(states)->state);
            RemoveFirstElement__t12ApeFixedList1Z10MCMgrState(states);
            return;
        }
        if (HasFlag6(self) && self->slot != -1 && self->idleFrames >= 5) {
            StartLogic(self, 0x26);
            self->slot = -1;
            self->b725 = 0;
        } else if (HasFlag8(self)) {
            if (self->b20 >= 2 || self->slot == -1) {
                StartLogic(self, 0x25);
            }
        } else if (HasFlag9(self)) {
            if (self->slot != -1) {
                StartLogic(self, 0x26);
            }
            self->slot = -1;
        } else if (!IsPresent(self)) {
            if (self->slot != -1 && self->idleFrames >= 5) {
                StartLogic(self, 0x26);
                self->slot = -1;
            }
        }
        break;
    }

    case 1:
        if (!self->idle) {
            return;
        }
        if (JobStartMemCardNewGameCheck__14MemCardManager(self)) {
            SetState(self, 2);
        } else {
            SetError();
            FinishLogic(self, 0);
        }
        break;

    case 2:
        if (self->idle) {
            FinishLogic(self, 1);
        }
        break;

    case 3: {
        int input;

        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB82), GetStr__Fi(0x71F), 0);
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
        }
        break;
    }

    case 4:
        if (CheckError(self, 9)) {
            return;
        }
        if (JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 0, 0, 0)) {
            SetState(self, 5);
        }
        break;

    case 5:
        if (CheckError(self, 9)) {
            return;
        }
        if (!self->idle) {
            return;
        }
        if (!IsPresent(self)) {
            SetState(self, 6);
        } else if (!HasFlag1(self) && !HasFlag2(self) && IsCardType1(self)) {
            SetState(self, 8);
        } else {
            FinishLogic(self, 1);
        }
        break;

    case 6: {
        int input;
        int expired;

        Strncpy__9ApeStringPcPCci(self->message,
                                  Make__9ApeStringPCce(GetStr__Fi(0xB6B), GetTotalOfClusterUseForSave__14MemCardManager()),
                                  sizeof(self->message));
        HUDDIAG_Show__FUiPcN21(6, self->message, GetStr__Fi(0x71F), GetStr__Fi(0xA75));
        if (CheckError(self, 9)) {
            HUDDIAG_Terminate__Fb(0);
            return;
        }
        self->timer += Inst__3Ape()->dt;
        input = HUDDIAG_GetLastInput__Fv();
        expired = self->timer >= 1.5f || input == 2;
        if (input == 1) {
            FinishLogic(self, 1);
        } else if (self->idle && expired) {
            self->timer = 0.0f;
            if (IsPresent(self)) {
                if (!HasFlag1(self) && !HasFlag2(self) && IsCardType1(self)) {
                    SetState(self, 8);
                } else {
                    SetState(self, 7);
                    JobStartMemCardNewGameCheck__14MemCardManager(self);
                }
                HUDDIAG_Terminate__Fb(0);
            } else {
                JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 0, 0, 0);
                if (input == 2) {
                    SetState(self, 5);
                }
            }
        }
        break;
    }

    case 7:
        HUDDIAG_Show__FUiPcN21(0, GetStr__Fi(0xB81), 0, 0);
        if (CheckError(self, 9)) {
            HUDDIAG_Terminate__Fb(0);
            return;
        }
        if (!self->idle) {
            return;
        }
        HUDDIAG_Terminate__Fb(0);
        if (!IsPresent(self)) {
            SetState(self, 6);
        } else if (!HasFlag1(self) && !HasFlag2(self) && IsCardType1(self)) {
            SetState(self, 8);
        } else {
            FinishLogic(self, 1);
        }
        break;

    case 8: {
        int input;
        int expired;

        Strncpy__9ApeStringPcPCci(self->message,
                                  Make__9ApeStringPCce(GetStr__Fi(0xB6A), GetTotalOfClusterUseForSave__14MemCardManager()),
                                  sizeof(self->message));
        HUDDIAG_Show__FUiPcN21(6, self->message, GetStr__Fi(0x71F), GetStr__Fi(0xA75));
        if (CheckError(self, 9)) {
            HUDDIAG_Terminate__Fb(0);
            return;
        }
        self->timer += Inst__3Ape()->dt;
        input = HUDDIAG_GetLastInput__Fv();
        expired = self->timer >= 1.5f || input == 2;
        if (input == 1) {
            FinishLogic(self, 1);
        } else if (self->idle && expired) {
            self->timer = 0.0f;
            if (HasFlag6(self) || input == 2) {
                ClearError();
                HUDDIAG_Terminate__Fb(0);
                SetState(self, 4);
            } else {
                JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 0, 0, 0);
            }
        }
        break;
    }

    case 9: {
        int input;

        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB82), GetStr__Fi(0x71F), 0);
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
        }
        break;
    }

    case 10:
        if (CheckError(self, 0x18)) {
            HUDDIAG_Terminate__Fb(0);
            return;
        }
        if (!self->idle) {
            return;
        }
        if (JobStartMemCardNewGameCheck__14MemCardManager(self)) {
            SetState(self, 11);
            ((MCMenuLogic *)self->logic.bytes)->newGame = 1;
        } else {
            SetError();
            FinishLogic(self, 0);
        }
        break;

    case 11:
        HUDDIAG_Show__FUiPcN21(0, GetStr__Fi(0xB81), 0, 0);
        if (CheckError(self, 0x18)) {
            HUDDIAG_Terminate__Fb(0);
            return;
        }
        if (!self->idle) {
            return;
        }
        HUDDIAG_Terminate__Fb(0);
        if (!IsPresent(self)) {
            SetState(self, 12);
        } else if (!IsCardType1(self)) {
            SetState(self, 14);
        } else {
            if (!HasFlag1(self)) {
                if (!HasFlag2(self)) {
                    SetState(self, 15);
                    return;
                }
            } else if (!HasFlag2(self)) {
                SetState(self, 16);
                return;
            }
            if (IsFolderBroken(self)) {
                self->slot = -1;
                SetState(self, 20);
            } else if (HasFlag2(self)) {
                SetState(self, 19);
            }
        }
        break;

    case 20: {
        int input;

        HUDDIAG_Show__FUiPcN21(5, GetStr__Fi(0xB8B), GetStr__Fi(0xA7A), GetStr__Fi(0x71D));
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            SetState(self, 21);
        } else if (input == 2) {
            ForgetSlot(self);
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
        } else if (self->idle) {
            if (IsPresent(self)) {
                JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 1, 0, 0);
            } else {
                HUDDIAG_Terminate__Fb(0);
                ForgetSlot(self);
                SetState(self, 11);
                JobStartMemCardNewGameCheck__14MemCardManager(self);
            }
        }
        break;
    }

    case 21:
        if (self->idle) {
            SetState(self, 22);
            ClearError();
            if (!JobStartDelSaveFolderFile__14MemCardManageri(self, 0)) {
                SetState(self, 23);
            }
        }
        break;

    case 22:
        HUDDIAG_Show__FUiPcN21(0, GetStr__Fi(0xB88), 0, 0);
        if (CheckError(self, 23)) {
            HUDDIAG_Terminate__Fb(0);
            return;
        }
        if (!self->idle) {
            return;
        }
        HUDDIAG_Terminate__Fb(0);
        SetState(self, 17);
        break;

    case 23: {
        int input;

        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB8A), GetStr__Fi(0x71F), 0);
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
            ForgetSlot(self);
        }
        break;
    }

    case 12: {
        int input;
        int expired;

        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB71), GetStr__Fi(0x71F), 0);
        if (CheckError(self, 0x18)) {
            HUDDIAG_Terminate__Fb(0);
            ForgetSlot(self);
            return;
        }
        self->timer += Inst__3Ape()->dt;
        input = HUDDIAG_GetLastInput__Fv();
        expired = self->timer >= 0.9f;
        if (input == 2) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
            ForgetSlot(self);
        } else if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            ForgetSlot(self);
            FinishLogic(self, 0);
        } else if (self->idle && expired) {
            self->timer = 0.0f;
            if (IsPresent(self)) {
                HUDDIAG_Terminate__Fb(0);
                SetState(self, 11);
                JobStartMemCardNewGameCheck__14MemCardManager(self);
            } else {
                JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 1, 0, 0);
            }
        }
        break;
    }

    case 13: {
        int input;
        int expired;

        Strncpy__9ApeStringPcPCci(self->message,
                                  Make__9ApeStringPCce(GetStr__Fi(0xB93), GetTotalOfClusterUseForSave__14MemCardManager()),
                                  sizeof(self->message));
        HUDDIAG_Show__FUiPcN21(5, self->message, GetStr__Fi(0xA7A), GetStr__Fi(0x71D));
        if (CheckError(self, 0x18)) {
            HUDDIAG_Terminate__Fb(0);
            return;
        }
        self->timer += Inst__3Ape()->dt;
        input = HUDDIAG_GetLastInput__Fv();
        expired = self->timer >= 0.9f;
        if (input == 2) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
        } else if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            if (IsNewGame(self)) {
                UPDATE_ChangeToLevel__Fib(1, 1);
            }
            FinishLogic(self, 1);
        } else if (self->idle && expired) {
            self->timer = 0.0f;
            if (IsPresent(self)) {
                HUDDIAG_Terminate__Fb(0);
                SetState(self, 11);
                JobStartMemCardNewGameCheck__14MemCardManager(self);
            } else {
                JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 1, 0, 0);
            }
        }
        break;
    }

    case 14: {
        int input;
        int expired;

        HUDDIAG_Show__FUiPcN21(5, GetStr__Fi(0xB6F), GetStr__Fi(0xA79), GetStr__Fi(0x71E));
        if (CheckError(self, 0x18)) {
            HUDDIAG_Terminate__Fb(0);
            return;
        }
        self->timer += Inst__3Ape()->dt;
        input = HUDDIAG_GetLastInput__Fv();
        expired = self->timer >= 0.9f;
        if (input == 2) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
            ForgetSlot(self);
        } else if (input == 1) {
            if (self->idle) {
                HUDDIAG_Terminate__Fb(0);
                SetState(self, 18);
                JobStartMemCardFormat__14MemCardManageri(self, 0);
            }
        } else if (self->idle && expired) {
            self->timer = 0.0f;
            if (!IsPresent(self)) {
                HUDDIAG_Terminate__Fb(0);
                SetState(self, 12);
            } else if (HasFlag6(self) && self->b20 >= 2) {
                HUDDIAG_Terminate__Fb(0);
                SetState(self, 11);
                JobStartMemCardNewGameCheck__14MemCardManager(self);
            } else {
                JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 0, 0, 0);
            }
        }
        break;
    }

    case 15: {
        int input;
        int expired;

        Strncpy__9ApeStringPcPCci(self->message,
                                  Make__9ApeStringPCce(GetStr__Fi(0xB94), GetTotalOfClusterUseForSave__14MemCardManager()),
                                  sizeof(self->message));
        HUDDIAG_Show__FUiPcN21(5, self->message, GetStr__Fi(0xA7A), GetStr__Fi(0x71D));
        self->timer += Inst__3Ape()->dt;
        input = HUDDIAG_GetLastInput__Fv();
        expired = self->timer >= 0.9f;
        if (input == 2 || self->error) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
            ForgetSlot(self);
        } else if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 1);
            ForgetSlot(self);
        } else if (self->idle && expired) {
            self->timer = 0.0f;
            if (!IsPresent(self)) {
                HUDDIAG_Terminate__Fb(0);
                SetState(self, 12);
            } else if (HasFlag6(self) && self->b20 >= 2) {
                HUDDIAG_Terminate__Fb(0);
                SetState(self, 11);
                JobStartMemCardNewGameCheck__14MemCardManager(self);
            } else {
                JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 0, 0, 0);
            }
        }
        break;
    }

    case 18:
        HUDDIAG_Show__FUiPcN21(0, GetStr__Fi(0xB84), 0, 0);
        if (CheckError(self, 0x18)) {
            HUDDIAG_Terminate__Fb(0);
            return;
        }
        if (!self->idle) {
            return;
        }
        HUDDIAG_Terminate__Fb(0);
        SetState(self, 17);
        break;

    case 16: {
        int input;
        int expired;

        HUDDIAG_Show__FUiPcN21(5, GetStr__Fi(0xB6E), GetStr__Fi(0xA7A), GetStr__Fi(0x71D));
        if (CheckError(self, 0x18)) {
            HUDDIAG_Terminate__Fb(0);
            return;
        }
        self->timer += Inst__3Ape()->dt;
        input = HUDDIAG_GetLastInput__Fv();
        expired = self->timer >= 0.9f;
        if (input == 2) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
            ForgetSlot(self);
        } else if (input == 1) {
            SetState(self, 17);
        } else if (self->idle && expired) {
            self->timer = 0.0f;
            if (!IsPresent(self)) {
                HUDDIAG_Terminate__Fb(0);
                FinishLogic(self, 0);
            } else if (HasFlag6(self) && self->b20 >= 2) {
                HUDDIAG_Terminate__Fb(0);
                FinishLogic(self, 0);
            } else {
                JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 0, 0, 0);
            }
        }
        break;
    }

    case 17:
        HUDDIAG_Show__FUiPcN21(0, GetStr__Fi(0xB6C), 0, 0);
        if (CheckError(self, 0x18)) {
            HUDDIAG_Terminate__Fb(0);
            return;
        }
        self->timer += Inst__3Ape()->dt;
        if (self->idle && self->timer > 0.2f) {
            HUDDIAG_Terminate__Fb(0);
            if (!CreateIconSysFile__14MemCardManagerPCcb(self, self->baseName, !HasFlag2(self))) {
                SetError();
                SetState(self, 24);
            } else {
                self->status.f2 = 1;
                self->status.f5 = 0;
                self->status.f4 = 0;
                self->status.f3 = 0;
                SetState(self, 19);
                self->cardType = 1;
            }
        }
        break;

    case 24: {
        int input;

        if (self->failedState == 18) {
            HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB87), GetStr__Fi(0x71F), 0);
        } else {
            HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB6D), GetStr__Fi(0x71F), 0);
        }
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
            ForgetSlot(self);
        }
        break;
    }

    case 19: {
        int choice;
        int mode;

        if (IsOverwrite(self)) {
            mode = 3;
        } else {
            mode = IsNewGame(self) ? 0 : 2;
        }

        if (UpdateLoadSaveGameMenu__14MemCardManager18MCLoadSaveMenuModeRi(self, mode, &choice)) {
            if (choice >= 0) {
                if (mode == 0) {
                    UPDATE_ChangeToLevel__Fib(1, 1);
                }
                FinishLogic(self, 1);
            } else if (!IsPresent(self)) {
                ClearError();
                SetState(self, 12);
            } else {
                FinishLogic(self, 0);
            }
        }
        break;
    }

    case 25:
        if (CheckError(self, 28)) {
            return;
        }
        if (!self->idle) {
            return;
        }
        if (JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 1, 0, 0)) {
            SetState(self, 26);
        } else {
            SetError();
            SetState(self, 28);
        }
        break;

    case 26:
        if (CheckError(self, 28)) {
            return;
        }
        if (!self->idle) {
            return;
        }
        if (IsPresent(self)) {
            SetState(self, 27);
        } else {
            SetError();
            SetState(self, 28);
        }
        break;

    case 27: {
        int choice;

        if (UpdateLoadSaveGameMenu__14MemCardManager18MCLoadSaveMenuModeRi(self, 1, &choice)) {
            if (choice >= 0) {
                FinishLogic(self, 1);
                UPDATE_ChangeToLevel__Fib(pGV->level, 1);
            } else if (!IsPresent(self)) {
                ClearError();
                SetState(self, 31);
            } else {
                FinishLogic(self, 0);
            }
        }
        break;
    }

    case 31: {
        int input;

        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB71), GetStr__Fi(0x71F), 0);
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
            ForgetSlot(self);
        } else if (self->idle) {
            if (IsPresent(self)) {
                ClearError();
                SetState(self, 25);
            } else {
                JobStartMemCardCheckInfo__14MemCardManagerbN31(self, 1, 1, 0, 0);
            }
        }
        break;
    }

    case 29:
        if (!self->idle) {
            return;
        }
        if (IsSaveReady(self)) {
            SetState(self, 26);
        } else {
            SetState(self, 30);
        }
        break;

    case 30: {
        int input;

        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB7A), GetStr__Fi(0x71F), 0);
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
            ForgetSlot(self);
        }
        break;
    }

    case 28: {
        int input;

        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB7F), GetStr__Fi(0x71F), 0);
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
        }
        break;
    }

    case 33:
        SetState(self, 32);
        self->logic.save.autoSave = 0;
        SetSaveRequest(1);
        break;

    case 32: {
        MCSaveLogic *logic = &self->logic.save;

        if (CheckError(self, 0x24)) {
            if (logic->autoSave) {
                SetSaveRequest(2);
                FinishLogic(self, 0);
            }
            return;
        }
        DrawBusyIcon(self, logic);
        if (self->slot < 0) {
            SetError();
            FinishLogic(self, 0);
            SetSaveRequest(0);
        } else if (self->idle) {
            AllocateSaveDataBuffer__14MemCardManager(self);
            ResetSaveSlot__14MemCardManager(self);
            if (JobStartReadSaveFile__14MemCardManagerPPvT1RUi(self, (void **)&self->saveData, &self->saveData2, &self->checksum)) {
                SetState(self, 34);
            } else {
                ReleaseSaveDataBuffer__14MemCardManager(self);
                SetError();
                FailSave(self, logic);
            }
        }
        break;
    }

    case 34: {
        MCSaveLogic *logic = &self->logic.save;
        SaveData *data;

        DrawBusyIcon(self, logic);
        if (!self->idle) {
            return;
        }
        data = self->saveData;
        if (self->error) {
            SetError();
            ReleaseSaveDataBuffer__14MemCardManager(self);
            FailSave(self, logic);
        } else if (data->magic != 0x4AF3DD83 || data->endMagic != 0xF3046C35 ||
                   data->checksum != self->checksum) {
            SetError();
            ReleaseSaveDataBuffer__14MemCardManager(self);
            FailSave(self, logic);
        } else if (JobStartCreateSaveSlotNonWait__14MemCardManageriPPvT2(self, self->slot, (void **)&self->saveData, &self->saveData2)) {
            SetState(self, 35);
        } else {
            SetError();
            ReleaseSaveDataBuffer__14MemCardManager(self);
            FailSave(self, logic);
        }
        break;
    }

    case 35: {
        MCSaveLogic *logic = &self->logic.save;

        DrawBusyIcon(self, logic);
        if (!self->idle) {
            return;
        }
        if (self->error) {
            SetError();
            ReleaseSaveDataBuffer__14MemCardManager(self);
            FailSave(self, logic);
        } else {
            ReleaseSaveDataBuffer__14MemCardManager(self);
            ResetSaveSlot__14MemCardManager(self);
            FinishLogic(self, 1);
        }
        break;
    }

    case 36: {
        int input;

        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB76), GetStr__Fi(0x71F), 0);
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            ReleaseSaveDataBuffer__14MemCardManager(self);
            ResetSaveSlot__14MemCardManager(self);
            ForgetSlot(self);
            FinishLogic(self, 0);
        }
        break;
    }

    case 38: {
        int input;

        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB77), GetStr__Fi(0x71F), 0);
        BeginMemCardGameMode__14MemCardManager(self);
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
            self->status.f9 = 0;
            self->status.f8 = 0;
        }
        break;
    }

    case 37: {
        int input;

        HUDDIAG_Show__FUiPcN21(5, GetStr__Fi(0xB95), GetStr__Fi(0xA7A), GetStr__Fi(0x71D));
        BeginMemCardGameMode__14MemCardManager(self);
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1) {
            SetState(self, 10);
            ((MCMenuLogic *)self->logic.bytes)->overwrite = 1;
            ((MCMenuLogic *)self->logic.bytes)->newGame = 0;
        } else if (input == 2) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
            self->status.f9 = 0;
            self->status.f8 = 0;
        }
        break;
    }

    case 39:
        if (CheckError(self, 40)) {
            return;
        }
        if (!self->idle) {
            return;
        }
        SetState(self, 11);
        ((MCMenuLogic *)self->logic.bytes)->newGame = 0;
        break;

    case 40: {
        int input;

        HUDDIAG_Show__FUiPcN21(1, GetStr__Fi(0xB74), GetStr__Fi(0x71F), 0);
        input = HUDDIAG_GetLastInput__Fv();
        if (input == 1) {
            HUDDIAG_Terminate__Fb(0);
            FinishLogic(self, 0);
        }
        break;
    }
    }
}
