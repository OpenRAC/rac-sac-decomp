/* JobStartCreateSaveSlotWait__14MemCardManageriPPvT2 -- 748 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the current game into a save slot and writes the save file at once: header, slot data and
 * checksum. The preview texture of the slot follows its level. A failed step is reported as a job
 * error and returns 0.
 * The texture is loaded in two places, for a slot without one and for a slot with another one.
 * The retail code holds the load once, but keeps the place of the slot in a saved register of its
 * own, which one load in the source does not need.
 */

typedef struct tm {
    int field[9];                   /* 0x00 */
} tm;

/* The game data kept in one save slot. */
typedef struct SaveSlotData {
    char pad_00000[0xECC];
    int level;                      /* 0x00ECC */
    int nextLevel;                  /* 0x00ED0: -1 when there is none */
    char pad_00ED4[0x1AC0C];
} SaveSlotData;

typedef struct SaveSlotInfo {
    tm time;                        /* 0x00 */
    int offset;                     /* 0x24: place of the slot's data in the file */
} SaveSlotInfo;

typedef struct MCSaveFileHeader {
    unsigned int unk_00;            /* 0x00 */
    SaveSlotInfo slots[4];          /* 0x04 */
    int checksum;                   /* 0xA4 */
    unsigned int unk_A8;            /* 0xA8 */
} MCSaveFileHeader;

typedef struct McpGlobals {
    char pad_000[0x3E0];
    SaveSlotData save;              /* 0x3E0 */
} McpGlobals;

typedef struct MemCardInfoReq {
    int port;                               /* 0x00 */
    unsigned char quick;                    /* 0x04 */
    unsigned char needFormatted;            /* 0x05 */
    unsigned char sync;                     /* 0x06 */
} MemCardInfoReq;

typedef struct MemCardOpenReq {
    int port;                               /* 0x00 */
    const char *name;                       /* 0x04 */
    int mode;                               /* 0x08 */
    int file;                               /* 0x0C: set once the file is open */
    unsigned char unk_10;                   /* 0x10 */
    unsigned char unk_11;                   /* 0x11 */
    unsigned char sync;                     /* 0x12 */
} MemCardOpenReq;

typedef struct MemCardWriteReq {
    int file;                               /* 0x00 */
    const void *buffer;                     /* 0x04 */
    int size;                               /* 0x08 */
    unsigned char sync;                     /* 0x0C */
} MemCardWriteReq;

typedef struct MemCardCloseReq {
    int file;                               /* 0x00 */
    unsigned char sync;                     /* 0x04 */
} MemCardCloseReq;

typedef struct TexVtbl {
    char pad_00[0x10];
    short relDelta;                         /* 0x10 */
    short relIndex;
    void (*release)(void *self);            /* 0x14 */
} TexVtbl;

typedef struct AglTexture {
    char pad_00[0xC];
    TexVtbl *vtbl;                          /* 0x0C */
    char pad_10[0x20];
    unsigned int hash;                      /* 0x30 */
} AglTexture;

typedef struct MCEntry {
    unsigned char used;             /* 0x00 */
    tm *time;                       /* 0x04 */
    SaveSlotData *data;             /* 0x08 */
    AglTexture *texture;            /* 0x0C */
} MCEntry;

typedef struct MemCardManager {
    char pad_000[0x24];
    MCEntry entry[4];                       /* 0x024 */
    char pad_064[0x2B8];
    unsigned char idle;                     /* 0x31C */
} MemCardManager;

typedef struct MemCardManagerRef {
    MemCardManager *ptr;
} MemCardManagerRef;

extern MemCardManagerRef _14MemCardManager$s_singletonInstance;
extern McpGlobals g_McpGlobals;
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void GLOBALVARS_TransferGameGadgetDataToMemcardData__Fv(void);
extern void GetSystemTime__14MemCardManagerR2tm(tm *time);
extern const char *GetSaveFileName__14MemCardManager(void);
extern void SetJobError__14MemCardManagerPCc(MemCardManager *self, const char *message);
extern unsigned int GetSaveLevelTextureNameHash__14MemCardManageri(int level);
extern const char *GetSaveLevelTextureName__14MemCardManageri(int level);
extern AglTexture *LoadFromFile__13AglTextureMgrPCcb(const char *name, int keep);
extern int OnStartCardInfo__14MemCardManagerPv(void *data);
extern int OnStartOpenFile__14MemCardManagerPv(void *data);
extern int OnStartWriteFile__14MemCardManagerPv(void *data);
extern int OnStartCloseFile__14MemCardManagerPv(void *data);

/* Brings the game data up to date and copies it into a slot. */
static __inline__ void StoreGameData(SaveSlotData *data)
{
    unsigned int size = sizeof(SaveSlotData);

    GLOBALVARS_TransferGameGadgetDataToMemcardData__Fv();
    memcpy(data, &g_McpGlobals.save, size);
}

static __inline__ void LoadSlotTexture(MemCardManager *self, int slot, int level)
{
    self->entry[slot].texture = LoadFromFile__13AglTextureMgrPCcb(GetSaveLevelTextureName__14MemCardManageri(level), 1);
}

static __inline__ void ReleaseTexture(AglTexture *texture)
{
    texture->vtbl->release((char *)texture + texture->vtbl->relDelta);
}

/* Gives a slot the preview texture of its level. */
static __inline__ void SetSlotTexture(MemCardManager *self, int slot, int level)
{
    if (!self->entry[slot].texture) {
        LoadSlotTexture(self, slot, level);
    } else if (GetSaveLevelTextureNameHash__14MemCardManageri(level) != self->entry[slot].texture->hash) {
        ReleaseTexture(self->entry[slot].texture);
        LoadSlotTexture(self, slot, level);
    }
}

int JobStartCreateSaveSlotWait__14MemCardManageriPPvT2(MemCardManager *self, int slot,
                                                          MCSaveFileHeader **header, SaveSlotData **saves)
{
    MemCardInfoReq card;
    MemCardOpenReq open;
    MemCardWriteReq writeHead;
    MemCardWriteReq writeSaves;
    MemCardWriteReq writeSum;
    MemCardCloseReq close;
    MCSaveFileHeader *head;
    SaveSlotData *data;

    if (!self->idle)
        return 0;
    if (slot < 0 || slot >= 4) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.ptr, 0);
        return 0;
    }
    head = *header;
    data = &(*saves)[slot];
    StoreGameData(data);
    switch (slot) {
    case 0:
        head->slots[0].offset = sizeof(MCSaveFileHeader);
        GetSystemTime__14MemCardManagerR2tm(&head->slots[0].time);
        self->entry[0].time = &head->slots[0].time;
        break;
    case 1:
        head->slots[1].offset = sizeof(MCSaveFileHeader) + sizeof(SaveSlotData);
        GetSystemTime__14MemCardManagerR2tm(&head->slots[1].time);
        self->entry[1].time = &head->slots[1].time;
        break;
    case 2:
        head->slots[2].offset = sizeof(MCSaveFileHeader) + 2 * sizeof(SaveSlotData);
        GetSystemTime__14MemCardManagerR2tm(&head->slots[2].time);
        self->entry[2].time = &head->slots[2].time;
        break;
    case 3:
        head->slots[3].offset = sizeof(MCSaveFileHeader) + 3 * sizeof(SaveSlotData);
        GetSystemTime__14MemCardManagerR2tm(&head->slots[3].time);
        self->entry[3].time = &head->slots[3].time;
        break;
    }
    if (data->level == 0) {
        data->level = 1;
    } else if (data->nextLevel != -1) {
        data->level = data->nextLevel;
        data->nextLevel = -1;
    }
    self->entry[slot].data = data;
    SetSlotTexture(self, slot, data->level);
    head->checksum++;

    card.sync = 1;
    card.port = 0;
    card.needFormatted = 1;
    if (!OnStartCardInfo__14MemCardManagerPv(&card)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.ptr, 0);
        return 0;
    }
    open.sync = 1;
    open.name = GetSaveFileName__14MemCardManager();
    open.file = -1;
    open.port = 0;
    open.mode = 0x200;
    open.unk_11 = 1;
    if (!OnStartOpenFile__14MemCardManagerPv(&open)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.ptr, 0);
        return 0;
    }
    writeHead.file = open.file;
    writeHead.size = sizeof(MCSaveFileHeader);
    writeHead.sync = 1;
    writeHead.buffer = head;
    if (!OnStartWriteFile__14MemCardManagerPv(&writeHead)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.ptr, 0);
        return 0;
    }
    writeSaves.buffer = *saves;
    writeSaves.size = 4 * sizeof(SaveSlotData);
    writeSaves.file = open.file;
    writeSaves.sync = 1;
    if (!OnStartWriteFile__14MemCardManagerPv(&writeSaves)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.ptr, 0);
        return 0;
    }
    writeSum.buffer = &head->checksum;
    writeSum.size = sizeof(head->checksum);
    writeSum.file = open.file;
    writeSum.sync = 1;
    if (!OnStartWriteFile__14MemCardManagerPv(&writeSum)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.ptr, 0);
        return 0;
    }
    close.file = open.file;
    close.sync = 1;
    if (!OnStartCloseFile__14MemCardManagerPv(&close)) {
        SetJobError__14MemCardManagerPCc(_14MemCardManager$s_singletonInstance.ptr, 0);
        return 0;
    }
    self->entry[slot].used = 1;
    return 1;
}
