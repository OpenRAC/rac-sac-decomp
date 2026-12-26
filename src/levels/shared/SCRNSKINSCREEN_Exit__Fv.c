/* SCRNSKINSCREEN_Exit__Fv -- 1092 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the skin selection screen and dresses the hero in the chosen skin,
 * loading the skin's world when its geometry is not in memory yet.
 * Adapted from rac-sac-decomp src/levels/shared/HEROSKIN_SwapGeomDef__Fv_L01.c.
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
extern unsigned char D_L01_002A0610[];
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
        void *name = D_L01_002A0610;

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
    char pad_10[0xBC];
    ApeGeomDef *def;                        /* 0xCC */
} HeroGeom;

typedef struct Moby {
    char pad_00[0x4C];
    HeroGeom *geom;                         /* 0x4C */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

typedef struct PlayerSave {
    signed char skin;                       /* 0x00 */
    char pad_01[3];
    int unk_04[12];                         /* 0x04 */
} PlayerSave;

typedef struct GlobalVars {
    char pad_00[0x19900];
    PlayerSave players[4];                  /* 0x19900 */
} GlobalVars;

extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;
extern int G_levelId;
extern void *D_L01_00263DF0;
extern int D_L01_00264FD0;
extern Moby *D_L01_00264FDC;
extern unsigned char D_L01_00264FE0;
extern const char D_L01_002A0660[];
extern const char D_L01_002A0670[];

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOBY_AnimateMobys__Ff(float dt);
extern void MOBY_PreDrawMobys__Fv(void);
extern int SCRNSKINSCREEN_IsLevelAllowSkinChange__Fv(void);
extern int SCRNSKINSCREEN_CurrentPlayerType__Fv(void);
extern void SCRNSKINSCREEN_ReleaseItemGeoInst__Fb(int unload);
extern const char *HEROSKIN_GetPlayerSkinName__F12SPHeroSkinId(int skin);
extern char *HEROSKIN_GetCookedCharName__F12SPHeroSkinIdPc(int skin, char *name);
extern void HEROSKIN_SwapWorld__FP8ApeWorld(void *world);
extern void HEROSKIN_SetSkinID__F12SPHeroSkinId(int skin);
extern void HEROSKIN_EndLoadSinglePlayerSkin__Fv(void);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern void *BeginLoad__8ApeWorldUi(unsigned int slot);
extern int Load__8ApeWorldPCcb(void *world, const char *path, int async);
extern void EndLoad__8ApeWorld(void *world);
extern void Snprintf__9ApeStringPciPCce(char *out, int size, const char *format, ...);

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

static __inline__ int IsPlayerType(int type, int wanted)
{
    return type == wanted;
}

static __inline__ int HasSkins(int type)
{
    if (type == 4) {
        return 0;
    }
    return 1;
}

void SCRNSKINSCREEN_Exit__Fv(void)
{
    int type;
    Moby *moby;

    if (D_L01_00264FDC != 0) {
        MOBY_DestroyMoby__FP4MobybN21(D_L01_00264FDC, 0, 0, 1);
        D_L01_00264FDC = 0;
    }
    if (!SCRNSKINSCREEN_IsLevelAllowSkinChange__Fv()) {
        SCRNSKINSCREEN_ReleaseItemGeoInst__Fb(1);
        D_L01_00263DF0 = 0;
        return;
    }
    type = SCRNSKINSCREEN_CurrentPlayerType__Fv();
    moby = g_pActivePlayer->moby;
    if (HasSkins(type)) {
        int skin = pGV->players[type].skin;

        if (G_levelId == 4 && !IsPlayerType(type, 1)) {
            skin = 11;
        } else if (G_levelId == 15 && !IsPlayerType(type, 1)) {
            skin = D_L01_00264FD0;
        } else if (D_L01_00264FD0 == 22) {
            skin = 18;
        } else if (D_L01_00264FD0 == 23) {
            skin = 19;
        } else if (D_L01_00264FD0 == 24) {
            skin = 20;
        } else if (D_L01_00264FD0 == 25) {
            skin = 21;
        }
        if (G_levelId != 21) {
            unsigned int hash;
            ApeGeomDef *def;
            HeroGeom *geom;

            HEROSKIN_EndLoadSinglePlayerSkin__Fv();
            hash = GenerateHash32__7ApeHashPCc(HEROSKIN_GetPlayerSkinName__F12SPHeroSkinId(skin));
            def = FindGeomDef(hash);
            if (def == 0) {
                char name[0x40];
                char path[0x40];

                SCRNSKINSCREEN_ReleaseItemGeoInst__Fb(1);
                if (HEROSKIN_GetCookedCharName__F12SPHeroSkinIdPc(skin, name)) {
                    D_L01_00263DF0 = BeginLoad__8ApeWorldUi(2);
                    Snprintf__9ApeStringPciPCce(path, sizeof(path), D_L01_002A0660, name);
                    if (Load__8ApeWorldPCcb(D_L01_00263DF0, path, 0) == 0) {
                        Snprintf__9ApeStringPciPCce(path, sizeof(path), D_L01_002A0670, name);
                        Load__8ApeWorldPCcb(D_L01_00263DF0, path, 0);
                    }
                    EndLoad__8ApeWorld(D_L01_00263DF0);
                    def = FindGeomDef(hash);
                }
            }
            geom = moby->geom;
            if (geom != 0 && def != 0 && geom->def != def) {
                SetGeomDef(geom, def);
                HEROSKIN_SwapWorld__FP8ApeWorld(D_L01_00263DF0);
                HEROSKIN_SetSkinID__F12SPHeroSkinId(skin);
                HEROSKIN_EndLoadSinglePlayerSkin__Fv();
                D_L01_00263DF0 = 0;
                MOBY_AnimateMobys__Ff(0.0f);
                MOBY_PreDrawMobys__Fv();
            }
        }
    }
    SCRNSKINSCREEN_ReleaseItemGeoInst__Fb(1);
    D_L01_00264FE0 = 0;
}
