/* MemCardMgrInitial__14MemCardManager -- 784 bytes. LEVEL11.REL 0x0753A8 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x2B8; 8 of 196 words differ.
 * Frame, saved registers and both texture lookups match. In the final
 * block, retail stores the save-menu title before building the card-globals
 * offset constant and stores the load-menu title before the address add.
 * The compiled code builds the offset constant first and places those two
 * stores after it. The new-game title store follows the half-word load in
 * both. This is an instruction scheduling mismatch confined to the tail.
 *
 * Loads two IRX modules and initializes the memory card library, logging
 * and returning if that initialization fails. Otherwise it looks up two
 * textures by hash through inline deferred-manager find helpers (creating
 * the free list on first use), selects the card slot from a global, and
 * clears the three menu title values.
 *
 * Reopen with the last statement rewritten so the global's address is not a
 * shared subexpression, for example reading the half-word and writing the
 * shifted word through separately declared members, or moving the title
 * clears after the shift store, to see whether the address calculation is
 * deferred.
 */
struct AglTexture {
    short refs;             /* 0x00 */
    char pad_02[0x2E];
    unsigned int hash;      /* 0x30 */
};

struct TexKey {
    unsigned int hash;      /* 0x00 */
};

struct ApeLList {
    char pad_00[0xC];
};

struct ApeFreeList {
    struct ApeLList lists[3]; /* 0x00 */
    int field_24;           /* 0x24 */
    char pad_28[0xC];
    char *name;             /* 0x34 */
    void *vtable;           /* 0x38 */
};

struct TexMgr {
    struct ApeFreeList *list;   /* 0x00 */
    unsigned int size;          /* 0x04 */
};

struct DefaultTex {
    char pad_00[0x14];
    struct AglTexture *tex; /* 0x14 */
};

struct DrawObjManager {
    char pad_00[0x223A8];
    struct DefaultTex *def; /* 0x223A8 */
};

struct MemCardManager {
    char pad_000[0x6D4];
    struct AglTexture *tex0;  /* 0x6D4 */
    struct AglTexture *tex1;  /* 0x6D8 */
    char pad_6DC[4];
    int slot;                 /* 0x6E0 */
    char pad_6E4[0x725 - 0x6E4];
    char flag;                /* 0x725 */
};

struct McpGlobals {
    char pad_00000[0x19EBC];
    union {
        unsigned short half;
        unsigned int word;
    } field;                  /* 0x19EBC */
};

extern char D_L11_002B54B8[];
extern char D_L11_002B54C8[];
extern char D_L11_002B54D8[];
extern char D_L11_002B17E0[];
extern char _vt$11ApeFreeList[];
extern char _vt$t12ApeTFreeList1Z10AglTexture[];
extern struct TexMgr *_t15AglTDeferredMgr1Z10AglTexture$s_pInst;
extern struct DrawObjManager *_14DrawObjManager$s_singletonInstance;
extern struct McpGlobals g_McpGlobals;
extern int _14MemCardManager$s_SAVE_MENU_TITLE;
extern int _14MemCardManager$s_LOAD_MENU_TITLE;
extern int _14MemCardManager$s_NEWGAME_MENU_TITLE;

extern void apePs2LoadIrx__FPCciT0(const char *, int, int);
extern int sceMcInit(void);
extern void Printf__6ApeLogPCce(const char *, ...);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int, int, int);
extern void Reset__8ApeLList(struct ApeLList *);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(struct ApeFreeList *, unsigned int, unsigned int, void *, int);
extern struct AglTexture *GetFirstObject__t12ApeTFreeList1Z10AglTexture(struct ApeFreeList *);
extern struct AglTexture *GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(struct ApeFreeList *, struct AglTexture *);
extern void UpdateMCStatus__14MemCardManagerb(struct MemCardManager *, int);

static inline void FreeList_ctor(struct ApeFreeList *l, unsigned int size, char *name)
{
    l->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&l->lists[0]);
    Reset__8ApeLList(&l->lists[1]);
    Reset__8ApeLList(&l->lists[2]);
    l->name = name;
    l->field_24 = 0;
    l->vtable = _vt$t12ApeTFreeList1Z10AglTexture;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(l, 200, size, 0, 0);
}

static inline struct AglTexture *TexFind(const struct TexKey *key)
{
    struct TexMgr *mgr = _t15AglTDeferredMgr1Z10AglTexture$s_pInst;
    struct AglTexture *tex;

    if (!mgr->list) {
        struct ApeFreeList *l = (struct ApeFreeList *)_Alloc__6ApeMemUi10ApeMemPooli(0x3C, 0, 0x10);
        FreeList_ctor(l, mgr->size, D_L11_002B17E0);
        mgr->list = l;
    }
    for (tex = GetFirstObject__t12ApeTFreeList1Z10AglTexture(mgr->list); tex;
         tex = GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(mgr->list, tex)) {
        if (tex->hash == key->hash)
            return tex;
    }
    return 0;
}

static inline struct AglTexture *TexLookup(const struct TexKey *key)
{
    struct AglTexture *tex = TexFind(key);
    if (tex)
        tex = (tex->refs > 0) ? tex : 0;
    return tex;
}

void MemCardMgrInitial__14MemCardManager(struct MemCardManager *self)
{
    unsigned short f;
    int idx;
    struct TexKey key;

    apePs2LoadIrx__FPCciT0(D_L11_002B54B8, 0, 0);
    apePs2LoadIrx__FPCciT0(D_L11_002B54C8, 0, 0);
    if (sceMcInit()) {
        Printf__6ApeLogPCce(D_L11_002B54D8);
        return;
    }
    key.hash = 0xA1800D55;
    self->tex0 = TexLookup(&key);
    if (!self->tex0)
        self->tex0 = _14DrawObjManager$s_singletonInstance->def->tex;
    key.hash = 0x1B59AAA8;
    self->tex1 = TexLookup(&key);
    UpdateMCStatus__14MemCardManagerb(self, 1);
    f = g_McpGlobals.field.half;
    idx = f - 1;
    if (f > 4) {
        self->slot = -1;
    } else {
        if (idx != -1)
            self->flag = 0;
        self->slot = idx;
    }
    _14MemCardManager$s_SAVE_MENU_TITLE = 0;
    _14MemCardManager$s_LOAD_MENU_TITLE = 0;
    _14MemCardManager$s_NEWGAME_MENU_TITLE = 0;
    g_McpGlobals.field.word = g_McpGlobals.field.half << 16;
}
