/* LEVEL_SetContinuePoint__FPC7MATRIX4UcUib -- 388 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Records where the player comes back after dying, with a message if wanted, and
 * saves the state of the level. Without a door given, the one of the player's own
 * moby is recorded.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    char pad_00[0x5C];
    unsigned int door;              /* 0x5C */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct ContinuePoint {
    MATRIX4 matrix;                 /* 0x00 */
    unsigned int door;              /* 0x40 */
    unsigned char unk_44;           /* 0x44 */
    unsigned char valid;            /* 0x45 */
} ContinuePoint;

typedef struct GlobalVars {
    char pad_00[0xF710];
    ContinuePoint continuePoint;    /* 0xF710 */
} GlobalVars;

typedef struct UberBOG {
    char pad_00[0x48];
    unsigned int varsSize;          /* 0x48 */
} UberBOG;

typedef struct LevelBackup {
    char pad_00[0xC];
    void *savedVars;                /* 0x0C */
    void *vars;                     /* 0x10 */
} LevelBackup;

typedef struct UberBOGRef {
    UberBOG *instance;              /* 0x00 */
} UberBOGRef;

typedef struct LevelBackupRef {
    LevelBackup *instance;          /* 0x00 */
} LevelBackupRef;

extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;
extern UberBOGRef G_UberBOG;
extern LevelBackupRef D_L01_0024D44C;
extern int G_levelId;
extern char G_LevelSaved[];
extern char G_LevelVars[];

extern int GLOBALVARS_IsInHardcoreMode__Fv(void);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void *FastMemCopy__FPvPCvUi(void *destination, const void *source, unsigned int words);
extern void GLOBALVARS_SaveLevelData__FUi(unsigned int level);
extern int GADGET_IsDbaseInitedForThisLevel__Fv(void);
extern void MEMCARDCLIENT_RequestAutoSave__Fib(int level, int force);

void LEVEL_SetContinuePoint__FPC7MATRIX4UcUib(const MATRIX4 *matrix, unsigned char unk_44, unsigned int door,
    int showMessage)
{
    ContinuePoint *point;

    if (door == 0) {
        door = g_pActivePlayer->moby->door;
    }
    point = &pGV->continuePoint;
    if (showMessage && !GLOBALVARS_IsInHardcoreMode__Fv()) {
        HUD_oneLiner__FPCcUi(0, 0x769);
    }
    point->matrix = *matrix;
    point->door = door;
    point->unk_44 = unk_44;
    point->valid = 1;
    memcpy(D_L01_0024D44C.instance->savedVars, D_L01_0024D44C.instance->vars,
        ((G_UberBOG.instance->varsSize + 0x1F) & ~0x1F) >> 3);
    FastMemCopy__FPvPCvUi(G_LevelSaved, G_LevelVars, 1);
    GLOBALVARS_SaveLevelData__FUi(G_levelId);
    if (GADGET_IsDbaseInitedForThisLevel__Fv()) {
        MEMCARDCLIENT_RequestAutoSave__Fib(G_levelId, 0);
    }
}
