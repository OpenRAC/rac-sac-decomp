/* MCPI_InitializeMcpGlobals__Fv -- 580 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the shared MCP globals into their initial condition:
 * clears the fields, publishes the volume memory functions and the font tables,
 * and initializes the callback array and the hero skins.
 */

typedef struct tCB_ARRAY_DATA {
    char pad_00[0x84];
} tCB_ARRAY_DATA;

typedef struct McpGlobals {
    int unk_00;                         /* 0x00 */
    int unk_04;                         /* 0x04 */
    char pad_08[0x4];
    int unk_0C;                         /* 0x0C */
    char pad_10[0x8];
    int unk_18;                         /* 0x18 */
    char pad_1C[0x4];
    int unk_20;                         /* 0x20 */
    int unk_24;                         /* 0x24 */
    int unk_28;                         /* 0x28 */
    unsigned char unk_2C;               /* 0x2C */
    int unk_30;                         /* 0x30 */
    char pad_34[0xC];
    int unk_40;                         /* 0x40 */
    int unk_44;                         /* 0x44 */
    int unk_48;                         /* 0x48 */
    int unk_4C;                         /* 0x4C */
    int unk_50;                         /* 0x50 */
    int unk_54;                         /* 0x54 */
    int unk_58;                         /* 0x58 */
    int unk_5C;                         /* 0x5C */
    int unk_60;                         /* 0x60 */
    int unk_64;                         /* 0x64 */
    int unk_68;                         /* 0x68 */
    int unk_6C;                         /* 0x6C */
    unsigned char unk_70;               /* 0x70 */
    char pad_71[0xFF];
    int unk_170;                        /* 0x170 */
    int unk_174;                        /* 0x174 */
    char pad_178[0x10];
    /* 0x188 */
    void (*initializeMemory)(int clear);
    void (*uninitializeMemory)(void);   /* 0x18C */
    unsigned int (*freeMemSize)(void);  /* 0x190 */
    unsigned int (*heapSize)(void);     /* 0x194 */
    void (*printStats)(void);           /* 0x198 */
    char pad_19C[0x4];
    void *(*getRamBase)(void);          /* 0x1A0 */
    int (*isInited)(void);              /* 0x1A4 */
    /* 0x1A8 */
    void (*waitForUnlock)(char *name, int block);
    /* 0x1AC */
    int (*lockForUse)(char *name, void (**callback)(void), int block);
    void (*unlockForUse)(char *name);   /* 0x1B0 */
    int (*isLocked)(void);              /* 0x1B4 */
    /* 0x1B8 */
    void *(*malloc)(void *heap, unsigned int size, char *file, unsigned int line);
    /* 0x1BC */
    void *(*calloc)(void *heap, unsigned int count, unsigned int size, char *file, unsigned int line);
    /* 0x1C0 */
    void *(*memalign)(void *heap, unsigned int align, unsigned int size, char *file, unsigned int line);
    void (*free)(void *ptr);            /* 0x1C4 */
    void *fontTableNormal;              /* 0x1C8 */
    void *fontTableJapanNormal;         /* 0x1CC */
    char pad_1D0[0x8];
    tCB_ARRAY_DATA callbacks;           /* 0x1D8 */
    char pad_25C[0x1BE34];
    unsigned char unk_1C090;            /* 0x1C090 */
    int unk_1C094;                      /* 0x1C094 */
    int unk_1C098;                      /* 0x1C098 */
    int unk_1C09C;                      /* 0x1C09C */
} McpGlobals;

typedef struct McpGlobalsRef {
    McpGlobals *instance;
} McpGlobalsRef;

extern McpGlobalsRef g_pMcpGlobals;
extern char FontTableNormal[];
extern char FontTableJapanNormal[];

extern void CB_ARRAY_Init__FP14tCB_ARRAY_DATA(tCB_ARRAY_DATA *data);
extern void HEROSKIN_Init__Fv(void);
extern void VOLMEM_InitializeMemory__Fb(int clear);
extern void VOLMEM_UnitializeMemory__Fv(void);
extern unsigned int VOLMEM_FreeMemSize__Fv(void);
extern unsigned int VOLMEM_HeapSize__Fv(void);
extern void VOLMEM_PrintStats__Fv(void);
extern int VOLMEM_IsInited__Fv(void);
extern void *VOLMEM_GetRamBase__Fv(void);
extern void VOLMEM_WaitForUnlock__FPcb(char *name, int block);
extern int VOLMEM_LockForUse__FPcPPFv_vb(char *name, void (**callback)(void), int block);
extern void VOLMEM_UnlockForUse__FPc(char *name);
extern int VOLMEM_IsLocked__Fv(void);
extern void *VOLMEM_malloc__FPvUiPcUi(void *heap, unsigned int size, char *file, unsigned int line);
extern void *VOLMEM_calloc__FPvUiUiPcUi(void *heap, unsigned int count, unsigned int size, char *file, unsigned int line);
extern void *VOLMEM_memalign__FPvUiUiPcUi(void *heap, unsigned int align, unsigned int size, char *file, unsigned int line);
extern void VOLMEM_free__FPv(void *ptr);

void MCPI_InitializeMcpGlobals__Fv(void)
{
    g_pMcpGlobals.instance->unk_00 = 5;
    g_pMcpGlobals.instance->unk_04 = -1;
    g_pMcpGlobals.instance->unk_0C = 2;
    g_pMcpGlobals.instance->unk_18 = 0;
    g_pMcpGlobals.instance->unk_68 = 0;
    g_pMcpGlobals.instance->unk_174 = 0;
    g_pMcpGlobals.instance->unk_6C = 0;
    g_pMcpGlobals.instance->unk_70 = 0;
    g_pMcpGlobals.instance->unk_170 = -1;
    g_pMcpGlobals.instance->unk_28 = 0;
    g_pMcpGlobals.instance->unk_2C = 0;
    g_pMcpGlobals.instance->unk_30 = 0;
    g_pMcpGlobals.instance->unk_20 = 0;
    g_pMcpGlobals.instance->unk_24 = 0;
    g_pMcpGlobals.instance->unk_40 = 0;
    g_pMcpGlobals.instance->unk_44 = -1;
    g_pMcpGlobals.instance->unk_48 = 0;
    g_pMcpGlobals.instance->unk_4C = 0;
    g_pMcpGlobals.instance->unk_64 = 0;
    g_pMcpGlobals.instance->unk_60 = 0;
    g_pMcpGlobals.instance->unk_5C = 0;
    g_pMcpGlobals.instance->unk_58 = 0;
    g_pMcpGlobals.instance->unk_54 = 0;
    g_pMcpGlobals.instance->unk_50 = 0;
    CB_ARRAY_Init__FP14tCB_ARRAY_DATA(&g_pMcpGlobals.instance->callbacks);

    g_pMcpGlobals.instance->initializeMemory = VOLMEM_InitializeMemory__Fb;
    g_pMcpGlobals.instance->uninitializeMemory = VOLMEM_UnitializeMemory__Fv;
    g_pMcpGlobals.instance->freeMemSize = VOLMEM_FreeMemSize__Fv;
    g_pMcpGlobals.instance->heapSize = VOLMEM_HeapSize__Fv;
    g_pMcpGlobals.instance->printStats = VOLMEM_PrintStats__Fv;
    g_pMcpGlobals.instance->isInited = VOLMEM_IsInited__Fv;
    g_pMcpGlobals.instance->getRamBase = VOLMEM_GetRamBase__Fv;
    g_pMcpGlobals.instance->waitForUnlock = VOLMEM_WaitForUnlock__FPcb;
    g_pMcpGlobals.instance->lockForUse = VOLMEM_LockForUse__FPcPPFv_vb;
    g_pMcpGlobals.instance->unlockForUse = VOLMEM_UnlockForUse__FPc;
    g_pMcpGlobals.instance->isLocked = VOLMEM_IsLocked__Fv;
    g_pMcpGlobals.instance->malloc = VOLMEM_malloc__FPvUiPcUi;
    g_pMcpGlobals.instance->calloc = VOLMEM_calloc__FPvUiUiPcUi;
    g_pMcpGlobals.instance->memalign = VOLMEM_memalign__FPvUiUiPcUi;
    g_pMcpGlobals.instance->free = VOLMEM_free__FPv;
    g_pMcpGlobals.instance->fontTableNormal = FontTableNormal;
    g_pMcpGlobals.instance->fontTableJapanNormal = FontTableJapanNormal;

    g_pMcpGlobals.instance->unk_1C090 = 0;
    g_pMcpGlobals.instance->unk_1C094 = 0;
    g_pMcpGlobals.instance->unk_1C098 = 0;
    g_pMcpGlobals.instance->unk_1C09C = 0;
    HEROSKIN_Init__Fv();
}
