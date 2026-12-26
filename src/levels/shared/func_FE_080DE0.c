/* Constructs the static objects of the renderer: the global state, the shader profile list,
 * the allocators, the render buffer, the nine render lists, the stencil shadow object with
 * its casters, and the default light direction. The retail code also counts through two arrays
 * whose elements need no construction.
 */

typedef struct ApeAllocator ApeAllocator;

typedef struct ApeLList {
    void *head;                     /* 0x00 */
    void *tail;                     /* 0x04 */
    int count;                      /* 0x08 */
} ApeLList;

typedef struct AglRenderList {
    int field_00;                   /* 0x00 */
    int field_04;                   /* 0x04 */
    unsigned int enabled : 1;       /* 0x08 */
    unsigned int flags : 31;
    const char *name;               /* 0x0C */
    ApeLList lists[2];              /* 0x10 */
    void *head;                     /* 0x28 */
    void *tail;                     /* 0x2C */
    int count;                      /* 0x30 */
    const void *vtable;             /* 0x34 */
} AglRenderList;

typedef struct ApeArray {
    void *items;                    /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    unsigned int size : 30;         /* 0x08 */
    unsigned int clear : 1;
    unsigned int unk_08_31 : 1;
    unsigned short itemSize;        /* 0x0C */
    ApeAllocator *allocator;        /* 0x10 */
} ApeArray;

typedef struct DeferredAllocator {
    void *list;                     /* 0x00 */
    int count;                      /* 0x04 */
} DeferredAllocator;

typedef struct ApeRect {
    short x;                        /* 0x00 */
    short y;                        /* 0x02 */
    short w;                        /* 0x04 */
    short h;                        /* 0x06 */
} ApeRect;

typedef struct AglGlobals {
    char pad_00[0x18];
    ApeRect scissor;                /* 0x18 */
    char pad_20[0xD0];
} AglGlobals;

typedef struct AglRenderParamsGlobals {
    int entries[32][2];             /* 0x000 */
    int count;                      /* 0x100 */
} AglRenderParamsGlobals;

typedef struct AglStencilShadows {
    char pad_00[0x48];
    const void *vtable;             /* 0x48 */
} AglStencilShadows;

typedef struct AVec3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} AVec3;

extern AglGlobals gaglGlobals;
extern ApeArray _19AglShaderProfileMgr$s_profileList;
extern DeferredAllocator _14AglVtxDeclBase$s_Allocator;
extern DeferredAllocator _11AglLightMgr$s_Allocator;
extern char _15AglRenderBuffer$s_renderBuf[];
extern AglRenderList s_opaque;
extern AglRenderList s_panorama;
extern AglRenderList s_preshadow;
extern AglRenderList s_translucent1;
extern AglRenderList s_translucent2;
extern AglRenderList s_effects1;
extern AglRenderList s_postShadow;
extern AglRenderList s_ui;
extern AglRenderList s_postPrim;
extern AglRenderParamsGlobals _26AglSubMeshRenderParamsBase$s_globals;
extern DeferredAllocator _25AglDeferredDestructionMgr$s_Allocator;
extern AglStencilShadows _23AglStencilShadowMgrBase$s_mainStencilShadowObj;
extern AVec3 _23AglStencilShadowMgrBase$s_lightVector;
extern ApeArray _23AglStencilShadowMgrBase$s_shadowCasters;

extern const char _vt$14AglIRenderList[];
extern const char _vt$19AglRenderListOpaque[];
extern const char _vt$24AglRenderListTranslucent[];
extern const char _vt$15AglRenderListUI[];
extern const char _vt$17AglStencilShadows[];
extern const char D_FE_00129B20[];
extern const char D_FE_00129B28[];
extern const char D_FE_00129B38[];
extern const char D_FE_00129B48[];
extern const char D_FE_00129B58[];
extern const char D_FE_00129B68[];
extern const char D_FE_00129B78[];
extern const char D_FE_00129B88[];
extern const char D_FE_00129B90[];

extern void *memset(void *out, int value, unsigned int size);
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeArray *self, unsigned int capacity, void *allocator, int flag);
extern void *__15AglRenderBuffer(void *self);
extern void Reset__16AglRenderListMgr(void);
extern void *__21AglStencilShadowsBase(void *self);

static __inline__ void ConstructRect(ApeRect *self, short x, short y, short w, short h)
{
    self->x = x;
    self->y = y;
    self->w = w;
    self->h = h;
}

static __inline__ void ConstructGlobals(AglGlobals *self)
{
    ConstructRect(&self->scissor, 0, 0, 0, 0);
    memset(self, 0, sizeof(AglGlobals));
}

static __inline__ void ConstructArray(ApeArray *self, unsigned int itemSize, unsigned int capacity)
{
    self->items = 0;
    self->count = 0;
    self->capacity = 0;
    self->size = 0;
    self->clear = 0;
    self->unk_08_31 = 0;
    self->allocator = 0;
    self->itemSize = itemSize;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(self, capacity, 0, 0);
}

static __inline__ void ConstructAllocator(DeferredAllocator *self, int count)
{
    self->list = 0;
    self->count = count;
}

static __inline__ void ConstructList(ApeLList *self)
{
    self->head = 0;
    self->tail = 0;
    self->count = 0;
}

static __inline__ void ConstructBaseRenderList(AglRenderList *self, const char *name)
{
    ApeLList *list;
    int left;

    self->vtable = _vt$14AglIRenderList;
    self->field_00 = 0;
    self->field_04 = 0;
    self->enabled = 0;
    self->name = name;
    list = self->lists;
    left = 1;
    do {
        ConstructList(list);
        list++;
        left--;
    } while (left != -1);
    self->head = 0;
    self->tail = 0;
    self->count = 0;
}

static __inline__ void ConstructOpaqueList(AglRenderList *self, const char *name)
{
    ConstructBaseRenderList(self, name);
    self->vtable = _vt$19AglRenderListOpaque;
}

static __inline__ void ConstructTranslucentList(AglRenderList *self, const char *name)
{
    ConstructBaseRenderList(self, name);
    self->vtable = _vt$24AglRenderListTranslucent;
}

static __inline__ void ConstructUIList(AglRenderList *self, const char *name)
{
    ConstructBaseRenderList(self, name);
    self->vtable = _vt$15AglRenderListUI;
}

/* The elements need no construction; only the count of the loop is left. */
static __inline__ void ConstructElements(int last)
{
    int left = last;

    do {
        left--;
    } while (left != -1);
}

static __inline__ void ConstructDown(AVec3 *self)
{
    self->y = -1.0f;
    self->x = 0.0f;
    self->z = 0.0f;
}

void func_FE_080DE0(int construct, int priority)
{
    if (priority == 0xFFFF && construct != 0) {
        ConstructGlobals(&gaglGlobals);
        ConstructArray(&_19AglShaderProfileMgr$s_profileList, sizeof(void *), 0x200);
        ConstructAllocator(&_14AglVtxDeclBase$s_Allocator, 0x20);
        ConstructAllocator(&_11AglLightMgr$s_Allocator, 0x80);
        __15AglRenderBuffer(_15AglRenderBuffer$s_renderBuf);
        Reset__16AglRenderListMgr();
        ConstructOpaqueList(&s_opaque, D_FE_00129B20);
        ConstructTranslucentList(&s_panorama, D_FE_00129B28);
        ConstructTranslucentList(&s_preshadow, D_FE_00129B38);
        ConstructTranslucentList(&s_translucent1, D_FE_00129B48);
        ConstructTranslucentList(&s_translucent2, D_FE_00129B58);
        ConstructTranslucentList(&s_effects1, D_FE_00129B68);
        ConstructOpaqueList(&s_postShadow, D_FE_00129B78);
        ConstructUIList(&s_ui, D_FE_00129B88);
        ConstructOpaqueList(&s_postPrim, D_FE_00129B90);
        _26AglSubMeshRenderParamsBase$s_globals.count = 0;
        ConstructAllocator(&_25AglDeferredDestructionMgr$s_Allocator, 0x400);
        ConstructElements(31);
        __21AglStencilShadowsBase(&_23AglStencilShadowMgrBase$s_mainStencilShadowObj);
        _23AglStencilShadowMgrBase$s_mainStencilShadowObj.vtable = _vt$17AglStencilShadows;
        ConstructElements(7);
        ConstructDown(&_23AglStencilShadowMgrBase$s_lightVector);
        ConstructArray(&_23AglStencilShadowMgrBase$s_shadowCasters, sizeof(void *), 0);
    }
}
