/* InitialTexture__14DrawObjManager -- 1508 bytes. LEVEL11.REL 0x06DB60 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xC; 63 of 377 words differ.
 * The function is the same size as retail but many words differ, starting
 * at the beginning: the compiled code loads the high half of the manager
 * instance address earlier and materialises the global addresses in
 * different registers. Throughout the loops, the order of the stores that
 * construct the free list (vtable, list pointer, zero field) also differs.
 * Mismatch class is register allocation and scheduling.
 *
 * Sets the three texture-count globals, then looks up two fixed textures
 * and every icon and particle texture by name hash in the deferred texture
 * manager, falling back to default textures and logging a warning for the
 * fixed and icon lookups that fail, and finally stores the two count words.
 *
 * Reopen with the deferred manager and free list modelled as real structs
 * with member functions and inline constructors, instead of byte-offset
 * casts, and with the free-list stores inside the loop bodies ordered zero
 * field first, then vtable, then list pointer, which is the order retail
 * uses there.
 */
struct ApeAllocator;

struct AglTexture {
    short refCount;                     /* 0x00 */
    char pad_02[0x2E];
    unsigned int hash;                  /* 0x30 */
};

struct ApeLList {
    char pad_00[0xC];
};

struct ApeTFreeList {
    struct ApeLList lists[3];           /* 0x00 */
    int field_24;                       /* 0x24 */
    char pad_28[0xC];
    void *field_34;                     /* 0x34 */
    void *vtable;                       /* 0x38 */
};

struct TextureRecord {
    char pad_00[0x14];
    struct AglTexture *texture;         /* 0x14 */
};

struct TxtIndex {
    unsigned int hash;                  /* 0x00 */
    struct AglTexture *texture;         /* 0x04 */
};

struct DrawObjManager {
    unsigned int numTextures;           /* 0x00000 */
    unsigned int numTexturesPlusOne;    /* 0x00004 */
    char pad_00008[0x2239C];
    struct TextureRecord *particleDefault; /* 0x223A4 */
    struct TextureRecord *defaultTexture;  /* 0x223A8 */
    char pad_223AC[0x4C];
    struct AglTexture *texture0;        /* 0x223F8 */
    struct AglTexture *texture1;        /* 0x223FC */
};

extern unsigned char *_t15AglTDeferredMgr1Z10AglTexture$s_pInst;
extern unsigned int _14DrawObjManager$s_totalNumOfTxt;
extern unsigned int _14DrawObjManager$s_numOfIconTxt;
extern unsigned int _14DrawObjManager$s_numOfParticleTxt;
extern struct TxtIndex _14DrawObjManager$s_iconTxtIndexArray[];
extern struct TxtIndex _14DrawObjManager$s_particleTxtIndexArray[];
extern char _vt$11ApeFreeList[];
extern char _vt$t12ApeTFreeList1Z10AglTexture[];
extern char D_L11_002B17E0[];
extern char D_L11_002B5228[];
extern char D_L11_002B5278[];
extern char D_L11_002B52C8[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, void *pool, int align);
extern void Reset__8ApeLList(void *self);
extern int Create__11ApeFreeListUiUiP12ApeAllocatorb(void *self, unsigned int size, unsigned int count,
                                                     struct ApeAllocator *alloc, int clear);
extern struct AglTexture *GetFirstObject__t12ApeTFreeList1Z10AglTexture(struct ApeTFreeList *self);
extern struct AglTexture *GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(struct ApeTFreeList *self,
                                                                                    struct AglTexture *obj);
extern char *Make__9ApeStringPCce(const char *fmt, ...);
extern void Warn__6ApeLogPCce(const char *fmt, ...);

static __inline__ void InitTextureList(struct ApeTFreeList *list, unsigned int count, void *pool)
{
    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->lists[0]);
    Reset__8ApeLList(&list->lists[1]);
    Reset__8ApeLList(&list->lists[2]);
    list->field_34 = pool;
    list->field_24 = 0;
    list->vtable = _vt$t12ApeTFreeList1Z10AglTexture;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xC8, count, 0, 0);
}

static __inline__ struct AglTexture *FindTexture(const unsigned int *hash)
{
    unsigned char *mgr;
    struct AglTexture *tex;

    mgr = _t15AglTDeferredMgr1Z10AglTexture$s_pInst;
    if (*(struct ApeTFreeList **)mgr == 0) {
        struct ApeTFreeList *list;

        list = _Alloc__6ApeMemUi10ApeMemPooli(0x3C, 0, 0x10);
        InitTextureList(list, *(unsigned int *)(mgr + 4), D_L11_002B17E0);
        *(struct ApeTFreeList **)mgr = list;
    }
    for (tex = GetFirstObject__t12ApeTFreeList1Z10AglTexture(*(struct ApeTFreeList **)mgr); tex != 0;
         tex = GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(*(struct ApeTFreeList **)mgr, tex)) {
        if (tex->hash == *hash)
            return tex;
    }
    return 0;
}

static __inline__ struct AglTexture *GetTexture(const unsigned int *hash)
{
    struct AglTexture *tex;

    if (*hash == 0)
        return 0;
    tex = FindTexture(hash);
    if (tex != 0)
        tex = tex->refCount > 0 ? tex : 0;
    return tex;
}

void InitialTexture__14DrawObjManager(struct DrawObjManager *self)
{
    unsigned int hash;
    unsigned int i;
    struct AglTexture *tex;

    _14DrawObjManager$s_totalNumOfTxt = 0x1BD;
    _14DrawObjManager$s_numOfIconTxt = 0x71;
    _14DrawObjManager$s_numOfParticleTxt = 0x14A;

    hash = 0xC320289C;
    tex = GetTexture(&hash);
    self->texture0 = tex;
    if (tex == 0) {
        Warn__6ApeLogPCce(Make__9ApeStringPCce(D_L11_002B5228));
        self->texture0 = self->defaultTexture->texture;
    }

    hash = 0xACF2CD73;
    tex = GetTexture(&hash);
    self->texture1 = tex;
    if (tex == 0) {
        Warn__6ApeLogPCce(Make__9ApeStringPCce(D_L11_002B5278));
        self->texture1 = self->defaultTexture->texture;
    }

    for (i = 1; i < _14DrawObjManager$s_numOfIconTxt; i++) {
        hash = _14DrawObjManager$s_iconTxtIndexArray[i].hash;
        _14DrawObjManager$s_iconTxtIndexArray[i].texture = GetTexture(&hash);
        if (_14DrawObjManager$s_iconTxtIndexArray[i].texture == 0) {
            Warn__6ApeLogPCce(Make__9ApeStringPCce(D_L11_002B52C8, i,
                                                   _14DrawObjManager$s_iconTxtIndexArray[i].hash));
            _14DrawObjManager$s_iconTxtIndexArray[i].texture = self->defaultTexture->texture;
        }
    }
    _14DrawObjManager$s_iconTxtIndexArray[0].texture = self->defaultTexture->texture;

    for (i = 0; i < _14DrawObjManager$s_numOfParticleTxt; i++) {
        hash = _14DrawObjManager$s_particleTxtIndexArray[i].hash;
        _14DrawObjManager$s_particleTxtIndexArray[i].texture = GetTexture(&hash);
        if (_14DrawObjManager$s_particleTxtIndexArray[i].texture == 0)
            _14DrawObjManager$s_particleTxtIndexArray[i].texture = self->particleDefault->texture;
    }

    *(unsigned int *)self = _14DrawObjManager$s_numOfIconTxt + _14DrawObjManager$s_numOfParticleTxt;
    self->numTexturesPlusOne = _14DrawObjManager$s_numOfIconTxt + _14DrawObjManager$s_numOfParticleTxt + 1;
}
