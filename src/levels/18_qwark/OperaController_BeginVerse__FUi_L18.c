/* OperaController_BeginVerse__FUi -- 2396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a verse of the opera: makes it the current one, sets the verse masks
 * of the stage pieces and of the level geometry that belongs to a group,
 * switches tie collision to match, and calls the start hook of the verse.
 */

typedef struct ApeLList { char pad_00[0xC]; } ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];                      /* 0x00 */
    void *field24;                          /* 0x24 */
    char pad_28[0xC];
    void *name;                             /* 0x34 */
    void *vtable;                           /* 0x38 */
} ApeFreeList;

typedef struct ApeGeomInstance {
    char pad_00[0xC8];
    unsigned int hash;                      /* 0xC8 */
    char pad_CC[0x4C];
    unsigned int verseMask;                 /* 0x118 */
    char pad_11C[0x34];
} ApeGeomInstance;

typedef struct ApeTWorldMgr {
    ApeFreeList *list;                      /* 0x00 */
    unsigned int count;                     /* 0x04 */
} ApeTWorldMgr;

/* The singleton holder: one pointer to the live manager. */
typedef struct WorldMgrRef {
    ApeTWorldMgr *instance;                 /* 0x00 */
} WorldMgrRef;

/* The hash a geometry instance is looked up by. */
typedef struct GeomKey {
    unsigned int hash;                      /* 0x00 */
} GeomKey;

typedef struct Chunk {
    char pad_00[0x4C];
    ApeGeomInstance *inst;                  /* 0x4C */
    char pad_50[0x2B];
    unsigned char group;                    /* 0x7B */
    char pad_7C[4];
} Chunk;

typedef struct ChunkClass {
    char pad_00[0xC];
    Chunk *chunks;                          /* 0x0C */
    char pad_10[0x2C];
    int count;                              /* 0x3C */
    char pad_40[0x10];
} ChunkClass;

typedef struct Tie {
    char pad_00[0x48];
    ApeGeomInstance *inst;                  /* 0x48 */
    char pad_4C[0x14];
    unsigned char group;                    /* 0x60 */
    char pad_61;
    unsigned char extraCount;               /* 0x62 */
    char pad_63;
} Tie;

typedef struct TieClass {
    char pad_00[0x10];
    Tie *ties;                              /* 0x10 */
    unsigned int count;                     /* 0x14 */
} TieClass;

typedef struct Shrub {
    char pad_00[0x44];
    ApeGeomInstance *inst;                  /* 0x44 */
    char pad_48[9];
    unsigned char extraCount;               /* 0x51 */
    unsigned char group;                    /* 0x52 */
    char pad_53;
} Shrub;

typedef struct ShrubClass {
    char pad_00[0x10];
    Shrub *shrubs;                          /* 0x10 */
    unsigned int count;                     /* 0x14 */
} ShrubClass;

typedef struct UberBOG {
    char pad_00[0x14];
    ShrubClass *shrubClasses;               /* 0x14 */
    unsigned int shrubClassCount;           /* 0x18 */
    char pad_1C[8];
    TieClass *tieClasses;                   /* 0x24 */
    unsigned int tieClassCount;             /* 0x28 */
    char pad_2C[8];
    ChunkClass *chunkClasses;               /* 0x34 */
    unsigned int chunkClassCount;           /* 0x38 */
} UberBOG;

/* The holder of the level geometry: one pointer to the loaded level. */
typedef struct UberBOGRef {
    UberBOG *level;                         /* 0x00 */
} UberBOGRef;

typedef struct OperaVars {
    char pad_00[0xC];
    int state;                              /* 0x0C */
    char pad_10[0x74];
    float field_84;                         /* 0x84 */
} OperaVars;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char state;                    /* 0x45 */
    unsigned char subState;                 /* 0x46 */
    char pad_47[0x11];
    OperaVars *vars;                        /* 0x58 */
    char pad_5C[0x14];
    int field_70;                           /* 0x70 */
    unsigned short field_74;                /* 0x74 */
} Moby;

typedef struct OperaController {
    char pad_00[0xC];
    Moby *moby;                             /* 0x0C */
} OperaController;

typedef struct Player {
    char pad_00[0x260];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x10];
    float field_274;                        /* 0x274 */
    float field_278;                        /* 0x278 */
} Player;

typedef struct VerseConfig {
    int group;                              /* 0x00 */
    char pad_04[8];
    void (*begin)(void);                    /* 0x0C */
    char pad_10[8];
    unsigned int flags;                     /* 0x18 */
    char pad_1C[4];
} VerseConfig;

/* The verse being played. */
typedef struct CurrentVerse {
    unsigned int verse;                     /* 0x00 */
} CurrentVerse;

extern WorldMgrRef _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z15ApeGeomInstance[];
extern unsigned char D_L18_0024ABC8[];
extern UberBOGRef G_UberBOG;
extern Player *g_pActivePlayer;
extern OperaController *D_L18_00214200;
extern CurrentVerse D_L18_00214204;
extern VerseConfig D_L18_0024CBE8[];
extern GeomKey D_L18_0034AF90;
extern GeomKey D_L18_0034AF94;
extern GeomKey D_L18_0034AF98;
extern GeomKey D_L18_0034AF9C;
extern GeomKey D_L18_0034AFA0;
extern GeomKey D_L18_0034AFA4;
extern GeomKey D_L18_0034AFA8;

extern void OperaTicketManager_NotifyContinuePointHit__Fv(void);
extern void OperaTicketManager_NotifyVerseSwitched__Fv(void);
extern void TIE_DisableCollision__FP3Tie(Tie *tie);
extern void TIE_EnableCollision__FP3Tie(Tie *tie);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);
extern ApeGeomInstance *GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(ApeFreeList *self);
extern ApeGeomInstance *GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(ApeFreeList *self, ApeGeomInstance *inst);

/* Finds a live geometry instance by the hash of its name. */
static __inline__ ApeGeomInstance *FindInWorldMgr(ApeTWorldMgr *mgr, const unsigned int *key)
{
    ApeGeomInstance *inst;

    for (inst = GetFirstObject__t12ApeTFreeList1Z15ApeGeomInstance(mgr->list); inst != 0;
         inst = GetNextObject__t12ApeTFreeList1Z15ApeGeomInstanceP15ApeGeomInstance(mgr->list, inst)) {
        unsigned int hash = inst->hash;

        if (hash == *key) {
            return inst;
        }
    }
    return 0;
}

static __inline__ ApeGeomInstance *FindGeomInstByKey(const unsigned int *key)
{
    ApeTWorldMgr *mgr = _t12ApeTWorldMgr1Z15ApeGeomInstance$s_pInst.instance;

    if (mgr->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        unsigned int count = mgr->count;
        void *name = D_L18_0024ABC8;

        list->vtable = _vt$11ApeFreeList;
        Reset__8ApeLList(&list->lists[0]);
        Reset__8ApeLList(&list->lists[1]);
        Reset__8ApeLList(&list->lists[2]);
        list->name = name;
        list->field24 = 0;
        list->vtable = _vt$t12ApeTFreeList1Z15ApeGeomInstance;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, sizeof(ApeGeomInstance), count, 0, 0);
        mgr->list = list;
    }
    return FindInWorldMgr(mgr, key);
}

int OperaController_BeginVerse__FUi(unsigned int verse)
{
    Moby *moby = D_L18_00214200->moby;
    OperaVars *vars = moby->vars;
    GeomKey key;
    unsigned int verseMask;
    unsigned int mask;
    int group;
    unsigned int chunkClass;
    unsigned int tieClass;
    unsigned int shrubClass;
    unsigned int playerFlags;

    if (D_L18_00214204.verse == verse) {
        return 0;
    }
    if (vars->state != 0) {
        return 0;
    }
    if (moby->state != 5 && moby->state != 1 && moby->state != 0) {
        return 0;
    }
    OperaTicketManager_NotifyContinuePointHit__Fv();
    OperaTicketManager_NotifyVerseSwitched__Fv();
    D_L18_00214204.verse = verse;
    moby->state = 2;
    moby->field_70 = 0;
    moby->subState = 0;
    vars->field_84 = 1.0f;
    vars->state = 1;

    key = D_L18_0034AF90;
    verseMask = 1 << D_L18_00214204.verse;
    FindGeomInstByKey(&key.hash)->verseMask = verseMask;
    key = D_L18_0034AF94;
    FindGeomInstByKey(&key.hash)->verseMask = verseMask;
    key = D_L18_0034AF98;
    FindGeomInstByKey(&key.hash)->verseMask = verseMask;
    key = D_L18_0034AF9C;
    FindGeomInstByKey(&key.hash)->verseMask = verseMask;
    key = D_L18_0034AFA0;
    FindGeomInstByKey(&key.hash)->verseMask = verseMask;
    key = D_L18_0034AFA4;
    FindGeomInstByKey(&key.hash)->verseMask = verseMask;
    key = D_L18_0034AFA8;
    FindGeomInstByKey(&key.hash)->verseMask = verseMask;

    group = D_L18_0024CBE8[D_L18_00214204.verse].group;
    mask = 1 << group;
    for (chunkClass = 0; chunkClass < G_UberBOG.level->chunkClassCount; chunkClass++) {
        ChunkClass *cls = &G_UberBOG.level->chunkClasses[chunkClass];
        Chunk *chunk = cls->chunks;
        Chunk *end = chunk + cls->count;

        for (; chunk != end; chunk++) {
            if (chunk->inst != 0) {
                if (chunk->group >= 1 && chunk->group <= 5 && chunk->group != group) {
                    chunk->inst->verseMask = mask;
                } else {
                    chunk->inst->verseMask = ~mask;
                }
            }
        }
    }
    for (tieClass = 0; tieClass < G_UberBOG.level->tieClassCount; tieClass++) {
        TieClass *cls = &G_UberBOG.level->tieClasses[tieClass];
        Tie *tie = cls->ties;
        unsigned int j;

        for (j = 0; j < cls->count; j++) {
            if (tie->group >= 1 && tie->group <= 5 && tie->group != group) {
                TIE_DisableCollision__FP3Tie(tie);
                if (tie->inst != 0) {
                    tie->inst->verseMask = mask;
                }
            } else {
                TIE_EnableCollision__FP3Tie(tie);
                if (tie->inst != 0) {
                    tie->inst->verseMask = ~mask;
                }
            }
            tie = (Tie *)((char *)tie + (tie->extraCount * 8 + sizeof(Tie)));
        }
    }
    for (shrubClass = 0; shrubClass < G_UberBOG.level->shrubClassCount; shrubClass++) {
        ShrubClass *cls = &G_UberBOG.level->shrubClasses[shrubClass];
        Shrub *shrub = cls->shrubs;
        unsigned int j;

        for (j = 0; j < cls->count; j++) {
            if (shrub->inst != 0) {
                if (shrub->group >= 1 && shrub->group <= 5 && shrub->group != group) {
                    shrub->inst->verseMask = mask;
                } else {
                    shrub->inst->verseMask = ~mask;
                }
            }
            shrub = (Shrub *)((char *)shrub + (shrub->extraCount * 8 + sizeof(Shrub)));
        }
    }
    playerFlags = D_L18_0024CBE8[D_L18_00214204.verse].flags | 5;
    g_pActivePlayer->moby->field_74 = ~playerFlags;
    g_pActivePlayer->field_274 = g_pActivePlayer->field_278;
    if (D_L18_0024CBE8[D_L18_00214204.verse].begin != 0) {
        D_L18_0024CBE8[D_L18_00214204.verse].begin();
    }
    return 1;
}
