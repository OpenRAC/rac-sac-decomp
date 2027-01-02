/* SCRNINVENTORY_InitItemGeoInst__Fv -- 940 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Picks the geometry hash for the current inventory item, finds its
 * geometry definition in the world manager's free list and, when the shown
 * instance differs, releases it and creates an instance of the new one.
 *
 * Adapted from rac-sac-decomp src/levels/shared/SCRNINVENTORY_InitItemGeoInst__Fv_L11.c.
 */

struct ApeGeomDef {
    char pad_00[0x60];
    unsigned int hash;              /* 0x60 */
};

struct ApeGeomInstance {
    char pad_00[0xCC];
    struct ApeGeomDef *def;         /* 0xCC */
};

struct DrawObjManager {
    char pad_00[0x48FA4];
    struct ApeGeomInstance *itemInst;   /* 0x48FA4 */
};

struct ApeLList {
    char pad_00[0xC];
};

struct ApeFreeList {
    struct ApeLList lists[3];       /* 0x00 */
    void *field24;                  /* 0x24 */
    char pad_28[0xC];
    void *field34;                  /* 0x34 */
    void *vtable;                   /* 0x38 */
};

struct ApeTWorldMgr {
    struct ApeFreeList *list;       /* 0x00 */
    unsigned int count;             /* 0x04 */
};

struct InventoryState {
    char pad_00[0x18];
    int item;                       /* 0x18 */
    char pad_1C[0x6C];
    int active;                     /* 0x88 */
};

struct ApeAllocator;

extern struct DrawObjManager *_14DrawObjManager$s_singletonInstance;
extern struct ApeTWorldMgr *_t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z10ApeGeomDef[];
extern unsigned char D_L24_00252C90[];
extern struct InventoryState D_L24_003581B8;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(struct ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(
    struct ApeFreeList *self, unsigned int elementSize, unsigned int count,
    struct ApeAllocator *allocator, int clear);
extern struct ApeGeomDef *GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(
    struct ApeFreeList *self);
extern struct ApeGeomDef *GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(
    struct ApeFreeList *self, struct ApeGeomDef *def);
extern void SCRNINVENTORY_ReleaseItemGeoInst__Fv(void);
extern struct ApeGeomInstance *Create__18ApeGeomInstanceMgrP10ApeGeomDef(
    struct ApeGeomDef *def);

/* The search key of the geometry lookup, kept on the stack. */
struct GeomKey {
    unsigned int hash;              /* 0x00 */
    char pad_04[0x4];
};

static inline struct DrawObjManager *DrawMgr(void)
{
    return _14DrawObjManager$s_singletonInstance;
}

static inline struct ApeGeomDef *FindInWorldMgr(struct ApeTWorldMgr *mgr, const unsigned int *key)
{
    struct ApeGeomDef *def;

    for (def = GetFirstObject__t12ApeTFreeList1Z10ApeGeomDef(mgr->list); def != 0;
         def = GetNextObject__t12ApeTFreeList1Z10ApeGeomDefP10ApeGeomDef(mgr->list, def)) {
        unsigned int hash = *key;

        if (def->hash == hash) {
            return def;
        }
    }
    return 0;
}

static inline struct ApeGeomDef *FindGeomDef(const unsigned int *key)
{
    struct ApeTWorldMgr *mgr = _t12ApeTWorldMgr1Z10ApeGeomDef$s_pInst;

    if (mgr->list == 0) {
        struct ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
        unsigned int count = mgr->count;
        void *name = D_L24_00252C90;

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

void SCRNINVENTORY_InitItemGeoInst__Fv(void)
{
    struct GeomKey key;
    unsigned int hash;
    struct ApeGeomInstance *inst;
    struct ApeGeomDef *def;

    if (D_L24_003581B8.active == 0) {
        return;
    }

    hash = 0;
    if (D_L24_003581B8.item == 0x2) {
        hash = 0x88DF4299;
    } else if (D_L24_003581B8.item == 0x6) {
        hash = 0x41FFB318;
    } else if (D_L24_003581B8.item == 0x4) {
        hash = 0x8E99D4B3;
    } else if (D_L24_003581B8.item == 0x5) {
        hash = 0xFBB45BD6;
    } else if (D_L24_003581B8.item == 0xA) {
        hash = 0x00269E48;
    } else if (D_L24_003581B8.item == 0x7) {
        hash = 0x459788F9;
    } else if (D_L24_003581B8.item == 0x9) {
        hash = 0xA0FBCD60;
    } else if (D_L24_003581B8.item == 0x8) {
        hash = 0x61C351AD;
    } else if (D_L24_003581B8.item == 0x3) {
        hash = 0x7170D751;
    } else if (D_L24_003581B8.item == 0x17) {
        hash = 0x6488238B;
    } else if (D_L24_003581B8.item == 0x1B) {
        hash = 0xA4A885C1;
    } else if (D_L24_003581B8.item == 0xB) {
        hash = 0x8712D7EA;
    } else if (D_L24_003581B8.item == 0xC) {
        hash = 0x4013384E;
    } else if (D_L24_003581B8.item == 0xF) {
        hash = 0xA0376F59;
    } else if (D_L24_003581B8.item == 0xD) {
        hash = 0x6B11F90E;
    } else if (D_L24_003581B8.item == 0x10) {
        hash = 0x4ABF4208;
    } else if (D_L24_003581B8.item == 0xE) {
        hash = 0x8573074A;
    } else if (D_L24_003581B8.item == 0x11) {
        hash = 0xAE705749;
    } else if (D_L24_003581B8.item == 0x12) {
        hash = 0xC7B79784;
    } else if (D_L24_003581B8.item == 0x18) {
        hash = 0xCA48BF2F;
    } else if (D_L24_003581B8.item == 0x1A) {
        hash = 0x6488238B;
    } else if (D_L24_003581B8.item == 0x19) {
        hash = 0x0CF1DA1D;
    } else if (D_L24_003581B8.item == 0x20) {
        hash = 0x4BE060EC;
    } else if (D_L24_003581B8.item == 0x21) {
        hash = 0x3B738DED;
    } else if (D_L24_003581B8.item == 0x22) {
        hash = 0x0BDF07A7;
    } else if (D_L24_003581B8.item == 0x23) {
        hash = 0x1B4E766E;
    } else if (D_L24_003581B8.item == 0x25) {
        hash = 0xCC4466CE;
    } else if (D_L24_003581B8.item == 0x26) {
        hash = 0x6C503E1B;
    } else if (D_L24_003581B8.item == 0x27) {
        hash = 0x2F9CC68B;
    }

    key.hash = hash;
    def = FindGeomDef(&key.hash);
    inst = DrawMgr()->itemInst;
    if (inst != 0 && hash == inst->def->hash) {
        return;
    }

    SCRNINVENTORY_ReleaseItemGeoInst__Fv();
    if (def != 0) {
        DrawMgr()->itemInst = Create__18ApeGeomInstanceMgrP10ApeGeomDef(def);
    }
}
