/* HEROSKIN_SwapGeomDef__Fv -- 820 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the hero the geometry of the selected skin, streaming the skin's world
 * in when it is not loaded. Levels with a fixed hero are left alone.
 */

typedef struct ApeGeomDef {
    char pad_00[0x60];
    unsigned int hash;                      /* 0x60 */
} ApeGeomDef;

typedef struct ApeLList { char pad_00[0xC]; } ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];                      /* 0x00 */
    void *field24;                          /* 0x24 */
    char pad_28[0xC];
    void *field34;                          /* 0x34 */
    void *vtable;                           /* 0x38 */
} ApeFreeList;

typedef struct ApeTWorldMgr {
    ApeFreeList *list;                      /* 0x00 */
    unsigned int count;                     /* 0x04 */
} ApeTWorldMgr;

extern ApeTWorldMgr *_t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z10ApeGeomDef[];
extern unsigned char D_L01_00293418[];
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);
extern ApeGeomDef *GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(ApeFreeList *self);
extern ApeGeomDef *GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(ApeFreeList *self, ApeGeomDef *def);

/* Finds a loaded geometry definition by the hash of its name. */
static __inline__ ApeGeomDef *FindInWorldMgr(ApeTWorldMgr *mgr, const unsigned int *key)
{
    ApeGeomDef *def;

    for (def = GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(mgr->list); def != 0;
         def = GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(mgr->list, def)) {
        unsigned int hash = *key;

        if (def->hash == hash) {
            return def;
        }
    }
    return 0;
}

static __inline__ ApeGeomDef *FindGeomDefByKey(const unsigned int *key)
{
    ApeTWorldMgr *mgr = _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;

    if (mgr->list == 0) {
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        unsigned int count = mgr->count;
        void *name = D_L01_00293418;

        list->vtable = _vt$11ApeFreeList;
        Reset__8ApeLList(&list->lists[0]);
        Reset__8ApeLList(&list->lists[1]);
        Reset__8ApeLList(&list->lists[2]);
        list->field34 = name;
        list->field24 = 0;
        list->vtable = _vt$t12ApeTFreeList1Z10ApeGeomDef;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xA0, count, 0, 0);
        mgr->list = list;
    }
    return FindInWorldMgr(mgr, key);
}

typedef struct GeomKey {
    unsigned int hash;                      /* 0x00 */
    char pad_04[4];
} GeomKey;

typedef struct GeomVtbl {
    char pad_00[0x48];
    short setDefDelta;                      /* 0x48 */
    short setDefIndex;
    void (*setGeomDef)(void *self, ApeGeomDef *def); /* 0x4C */
} GeomVtbl;

typedef struct HeroGeom {
    char pad_00[0xC];
    GeomVtbl *vtbl;                         /* 0x0C */
} HeroGeom;

typedef struct HeroMoby {
    char pad_00[0x4C];
    HeroGeom *geom;                         /* 0x4C */
} HeroMoby;

typedef struct Player {
    char pad_00[0x260];
    HeroMoby *moby;                         /* 0x260 */
} Player;

extern const char *HEROSKIN_GetPlayerSkinName__F12SPHeroSkinId(int skin);
extern void HEROSKIN_GetCookedCharName__F12SPHeroSkinIdPc(int skin, char *name);
extern void HEROSKIN_SwapWorld__FP8ApeWorld(void *world);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern void *BeginLoad__8ApeWorldUi(unsigned int slot);
extern int Load__8ApeWorldPCcb(void *world, const char *path, int async);
extern void EndLoad__8ApeWorld(void *world);
extern void Snprintf__9ApeStringPciPCce(char *out, int size, const char *format, ...);
extern int GLOBAL_GetFlag__FUiUc(unsigned int flag, unsigned char player);
extern Player *g_pActivePlayer;
extern int G_levelId;
extern int D_L01_00254140;
extern void *D_L01_00254144;
extern const char D_L01_00293938[];
extern const char D_L01_00293948[];

static __inline__ ApeGeomDef *FindGeomDef(unsigned int hash)
{
    GeomKey key;

    key.hash = hash;
    return FindGeomDefByKey(&key.hash);
}

static __inline__ void SetGeomDef(HeroGeom *geom, ApeGeomDef *def)
{
    geom->vtbl->setGeomDef((char *)geom + geom->vtbl->setDefDelta, def);
}

void HEROSKIN_SwapGeomDef__Fv(void)
{
    Player *player;
    unsigned int hash;
    ApeGeomDef *def;

    if (G_levelId == 4 && !GLOBAL_GetFlag__FUiUc(0xA9, 0xFF)) {
        return;
    }
    if (G_levelId == 8 || G_levelId == 17 || G_levelId == 20 || G_levelId == 21 || G_levelId == 24
        || G_levelId == 26 || G_levelId == 28 || G_levelId == 32) {
        return;
    }
    player = g_pActivePlayer;
    hash = GenerateHash32__7ApeHashPCc(HEROSKIN_GetPlayerSkinName__F12SPHeroSkinId(D_L01_00254140));
    def = FindGeomDef(hash);
    if (def == 0) {
        char name[0x40];
        char path[0x40];

        HEROSKIN_SwapWorld__FP8ApeWorld(0);
        HEROSKIN_GetCookedCharName__F12SPHeroSkinIdPc(D_L01_00254140, name);
        D_L01_00254144 = BeginLoad__8ApeWorldUi(2);
        Snprintf__9ApeStringPciPCce(path, sizeof(path), D_L01_00293938, name);
        if (Load__8ApeWorldPCcb(D_L01_00254144, path, 0) == 0) {
            Snprintf__9ApeStringPciPCce(path, sizeof(path), D_L01_00293948, name);
            Load__8ApeWorldPCcb(D_L01_00254144, path, 0);
        }
        EndLoad__8ApeWorld(D_L01_00254144);
        def = FindGeomDef(hash);
        if (def == 0) {
            return;
        }
    }
    SetGeomDef(player->moby->geom, def);
}
