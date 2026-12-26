/* __19AglRenderTargetBase20AglRenderTargetEType -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a render target of a type that draws to the primary surface.
 *
 * The retail code also counts through six elements that need no set-up.
 */

typedef struct ApeBaseObj {
    short refCount;                 /* 0x00 */
    unsigned int type : 6;          /* 0x02 */
    unsigned int field_02_6 : 10;
    unsigned int uniqueID : 22;     /* 0x04 */
    unsigned int state : 4;
    unsigned int field_07_2 : 6;
    void *tag;                      /* 0x08 */
    const void *vtbl;               /* 0x0C */
} ApeBaseObj;

typedef struct ApeBaseObjStatics {
    unsigned int uniqueID;
} ApeBaseObjStatics;

typedef struct ApeRect {
    unsigned short left;            /* 0x00 */
    unsigned short top;             /* 0x02 */
    unsigned short right;           /* 0x04 */
    unsigned short bottom;          /* 0x06 */
} ApeRect;

typedef struct AglFog {
    char pad_00[0x10];
} AglFog;

typedef struct AglRenderSurface AglRenderSurface;

typedef struct AglTexture {
    unsigned short refCount;        /* 0x00 */
    char pad_02[0xAE];
    AglRenderSurface *surface;      /* 0xB0 */
} AglTexture;

typedef struct AglRenderTargetBase {
    ApeBaseObj base;                /* 0x00 */
    char name[0x20];                /* 0x10 */
    unsigned char type;             /* 0x30 */
    char pad_31[0xF];
    ApeRect viewport;               /* 0x40 */
    ApeRect scissor;                /* 0x48 */
    char pad_50[4];
    AglFog fogs[2];                 /* 0x54 */
    char pad_74[0x6C];
    AglRenderSurface *surface;      /* 0xE0 */
    AglTexture *texture;            /* 0xE4 */
} AglRenderTargetBase;

extern const char _vt$10ApeBaseObj[];
extern const char _vt$19AglRenderTargetBase[];
extern ApeBaseObjStatics _10ApeBaseObj$s_uniqueID;
extern const char D_FE_00129908[];
extern AglRenderSurface *_20AglRenderSurfaceBase$s_pPrimary;
extern void *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void **self, void *tag);
extern void Reset__6AglFog(AglFog *self);
extern void Init__19AglRenderTargetBase(AglRenderTargetBase *self);
extern char *StrncpyTerm__9ApeStringPcPCci(char *dst, const char *src, int size);

static __inline__ void ConstructBase(ApeBaseObj *self, unsigned int type)
{
    self->refCount = 1;
    self->type = type;
    self->vtbl = _vt$10ApeBaseObj;
    self->uniqueID = ++_10ApeBaseObj$s_uniqueID.uniqueID;
    self->state = 0;
    __t10ApeTRefPtr1Z6ApeTagP6ApeTag(&self->tag, 0);
}

static __inline__ void ConstructRect(ApeRect *self)
{
    self->left = 0;
    self->top = 0;
    self->right = 0;
    self->bottom = 0;
}

static __inline__ void SetName(AglRenderTargetBase *self, const char *name)
{
    StrncpyTerm__9ApeStringPcPCci(self->name, name, sizeof(self->name));
}

AglRenderTargetBase *__19AglRenderTargetBase20AglRenderTargetEType(AglRenderTargetBase *self, unsigned int type)
{
    ConstructBase(&self->base, 0);
    self->base.vtbl = _vt$19AglRenderTargetBase;
    ConstructRect(&self->viewport);
    ConstructRect(&self->scissor);
    {
        AglFog *fog = self->fogs;
        int i;

        for (i = 1; i != -1; i--, fog++)
            Reset__6AglFog(fog);
    }
    {
        int i;

        for (i = 5; i != -1; i--)
            ;
    }
    self->type = type;
    self->surface = _20AglRenderSurfaceBase$s_pPrimary;
    self->texture = 0;
    Init__19AglRenderTargetBase(self);
    SetName(self, D_FE_00129908);
    return self;
}
