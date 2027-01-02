/* func_L11_03CAB0 -- 896 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Maps an object type id to a name hash, finds the geometry definition with
 * that hash in the world manager's free list (creating the list on first
 * use) and makes it the draw manager's current geometry instance.
 */

struct ApeGeomDef {
    char pad_00[0x60];
    unsigned int hash; /* 0x60 */
};

struct ApeLList {
    char pad_00[0xC];
};

struct ApeAllocator;

struct ApeTFreeList {
    struct ApeLList list0;  /* 0x00 */
    struct ApeLList list1;  /* 0x0C */
    struct ApeLList list2;  /* 0x18 */
    int pad_24;             /* 0x24 */
    char pad_28[0xC];
    void *pad_34;           /* 0x34 */
    void *vtbl;             /* 0x38 */
};

struct WorldMgr {
    struct ApeTFreeList *list; /* 0x00 */
    unsigned int count;        /* 0x04 */
};

struct GeomInstance {
    char pad_00[0xCC];
    struct ApeGeomDef *def; /* 0xCC */
};

struct DrawObjManager {
    char pad_00[0x22BA4];
    struct GeomInstance *current; /* 0x22BA4 */
};

struct Owner {
    char pad_00[0x94];
    int active;       /* 0x94 */
    char pad_98[0x44];
    unsigned int type; /* 0xDC */
};

extern struct WorldMgr *_t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern struct DrawObjManager *_14DrawObjManager$s_singletonInstance;
extern char _vt$11ApeFreeList[];
extern char _vt$t12ApeTFreeList1Z10ApeGeomDef[];
extern char D_L11_002AC818[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int a, int b);
extern void Reset__8ApeLList(struct ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(
    struct ApeTFreeList *self, unsigned int elementSize, unsigned int count,
    struct ApeAllocator *allocator, int clear);
extern struct ApeGeomDef *GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(
    struct ApeTFreeList *self);
extern struct ApeGeomDef *GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(
    struct ApeTFreeList *self, struct ApeGeomDef *obj);
extern struct GeomInstance *Create__18ApeGeomInstanceMgrP10ApeGeomDef(
    struct ApeGeomDef *def);
extern void func_L11_03CE30(void);

static inline struct ApeTFreeList *MakeList(struct WorldMgr *mgr)
{
    struct ApeTFreeList *fl;
    unsigned int count;
    void *tag;

    fl = (struct ApeTFreeList *)_Alloc__6ApeMemUi10ApeMemPooli(0x3C, 0, 0x10);
    count = mgr->count;
    tag = D_L11_002AC818;
    fl->vtbl = _vt$11ApeFreeList;
    Reset__8ApeLList(&fl->list0);
    Reset__8ApeLList(&fl->list1);
    Reset__8ApeLList(&fl->list2);
    fl->pad_34 = tag;
    fl->pad_24 = 0;
    fl->vtbl = _vt$t12ApeTFreeList1Z10ApeGeomDef;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(fl, 0xA0, count, 0, 0);
    return fl;
}

static inline struct ApeGeomDef *FindDef(unsigned int key)
{
    unsigned int *phash = &key;
    struct WorldMgr *mgr = _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
    struct ApeGeomDef *obj;
    unsigned int k;

    if (!mgr->list)
        mgr->list = MakeList(mgr);
    for (obj = GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(mgr->list); obj;
         obj = GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(mgr->list, obj)) {
        k = *phash;
        if (obj->hash == k)
            return obj;
    }
    return 0;
}

void func_L11_03CAB0(struct Owner *self)
{
    unsigned int hash;
    unsigned int type;
    struct ApeGeomDef *found;
    struct DrawObjManager *dm;

    if (!self->active)
        return;
    type = self->type;
    hash = 0;
    if (type == 2)
        hash = 0x88DF4299U;
    else if (type == 6)
        hash = 0x41FFB318U;
    else if (type == 4)
        hash = 0x8E99D4B3U;
    else if (type == 5)
        hash = 0xFBB45BD6U;
    else if (type == 10)
        hash = 0x00269E48U;
    else if (type == 7)
        hash = 0x459788F9U;
    else if (type == 9)
        hash = 0xA0FBCD60U;
    else if (type == 8)
        hash = 0x61C351ADU;
    else if (type == 3)
        hash = 0x7170D751U;
    else if (type == 11)
        hash = 0x8712D7EAU;
    else if (type == 12)
        hash = 0x4013384EU;
    else if (type == 15)
        hash = 0xA0376F59U;
    else if (type == 13)
        hash = 0x6B11F90EU;
    else if (type == 16)
        hash = 0x4ABF4208U;
    else if (type == 14)
        hash = 0x8573074AU;
    else if (type == 17)
        hash = 0xAE705749U;
    else if (type == 18)
        hash = 0xC7B79784U;
    else if (type == 24)
        hash = 0xCA48BF2FU;
    else if (type == 26)
        hash = 0x6488238BU;
    else if (type == 25)
        hash = 0x0CF1DA1DU;
    else if (type == 32)
        hash = 0x4BE060ECU;
    else if (type == 33)
        hash = 0x3B738DEDU;
    else if (type == 34)
        hash = 0x0BDF07A7U;
    else if (type == 35)
        hash = 0x1B4E766EU;
    else if (type == 37)
        hash = 0xCC4466CEU;
    else if (type == 38)
        hash = 0x6C503E1BU;
    else if (type == 39)
        hash = 0x2F9CC68BU;

    found = FindDef(hash);
    if (_14DrawObjManager$s_singletonInstance->current &&
        hash == _14DrawObjManager$s_singletonInstance->current->def->hash)
        return;
    func_L11_03CE30();
    if (found) {
        dm = _14DrawObjManager$s_singletonInstance;
        dm->current = Create__18ApeGeomInstanceMgrP10ApeGeomDef(found);
    }
}
