/* Init__19AglRenderTargetBase -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a render target its default projection, fog, camera, viewport, name
 * and callbacks.
 */

typedef unsigned int u32;

/* One virtual method: the adjustment of the object, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeBaseObj {
    short refCount;                         /* 0x00 */
    u32 type : 6;                           /* 0x02 */
    u32 id : 22;                            /* 0x04 */
    u32 flags : 4;
    void *tag;                              /* 0x08 */
    const VMethod *vtbl;                    /* 0x0C */
} ApeBaseObj;

typedef struct ApeRect {
    unsigned short left;                    /* 0x00 */
    unsigned short top;                     /* 0x02 */
    unsigned short right;                   /* 0x04 */
    unsigned short bottom;                  /* 0x06 */
} ApeRect;

typedef struct APERGBA {
    unsigned char r, g, b, a;
} APERGBA;

typedef struct AglFog {
    unsigned char enabled;                  /* 0x00 */
    unsigned char pad_01;
    APERGBA color;                          /* 0x02 */
    float start;                            /* 0x08 */
    float end;                              /* 0x0C */
} AglFog;

typedef struct AVec4 {
    float x, y, z, w;
} AVec4;

typedef struct AglRenderSurface {
    char pad_00[0x28];
    int width;                              /* 0x28 */
    int height;                             /* 0x2C */
} AglRenderSurface;

typedef struct AglRenderTargetBase {
    ApeBaseObj base;                        /* 0x00 */
    char name[0x20];                        /* 0x10 */
    char pad_30[0x24];
    AglFog fogs[2];                         /* 0x54 */
    char pad_74[0x6C];
    AglRenderSurface *surface;              /* 0xE0 */
    void *texture;                          /* 0xE4 */
    void *callbacks[2];                     /* 0xE8 */
    char pad_F0[0x08];
    void *fxHandler;                        /* 0xF8 */
    void *overrideShader;                   /* 0xFC */
} AglRenderTargetBase;

typedef struct AglGlobals {
    ApeRect screen;                         /* 0x00 */
    char pad_08[0x08];
    float aspectRatio;                      /* 0x10 */
} AglGlobals;

typedef struct AMtx AMtx;

extern const AMtx _9AMtxConst$IDENTITY;
extern AglGlobals gaglGlobals;
extern char D_FE_001298F8[];

extern void SetProjectionType__19AglRenderTargetBase24AglRenderTargetEProjType(AglRenderTargetBase *self, int type);
extern void SetFOV__19AglRenderTargetBasef(AglRenderTargetBase *self, float fov);
extern void SetNearZClip__19AglRenderTargetBasef(AglRenderTargetBase *self, float nearZ);
extern void SetFarZClip__19AglRenderTargetBasef(AglRenderTargetBase *self, float farZ);
extern APERGBA *Set__7ApeRGBAUcUcUcUc(APERGBA *self, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
extern void SetWorldToCameraMtx__19AglRenderTargetBaseRC4AMtx(AglRenderTargetBase *self, const AMtx *mtx);
extern void SetViewport__19AglRenderTargetBaseRC7ApeRect(AglRenderTargetBase *self, const ApeRect *rect);
extern void SetAspectRatio__19AglRenderTargetBasef(AglRenderTargetBase *self, float ratio);
extern char *StrncpyTerm__9ApeStringPcPCci(char *to, const char *from, int size);
extern void *GetFxHandler__18AglPostProcMgrBase(void);

static __inline__ void SetRect(ApeRect *self, unsigned short left, unsigned short top, unsigned short right,
                               unsigned short bottom)
{
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static __inline__ AglFog *GetFog(AglRenderTargetBase *self, unsigned char index)
{
    return &self->fogs[index];
}

static __inline__ void ClearCallbacks(AglRenderTargetBase *self)
{
    int i;

    for (i = 0; i < 2; i++)
        self->callbacks[i] = 0;
}

void Init__19AglRenderTargetBase(AglRenderTargetBase *self)
{
    unsigned int i;

    self->base.type = 5;
    SetProjectionType__19AglRenderTargetBase24AglRenderTargetEProjType(self, 1);
    SetFOV__19AglRenderTargetBasef(self, 55.0f);
    SetNearZClip__19AglRenderTargetBasef(self, 1.0f);
    SetFarZClip__19AglRenderTargetBasef(self, 100.0f);
    for (i = 0; i < 2; i++) {
        AglFog *fog = GetFog(self, i);
        APERGBA color;

        fog->enabled = 0;
        Set__7ApeRGBAUcUcUcUc(&color, 255, 0, 255, 0);
        fog->color = color;
        fog->start = 999.0f;
        fog->end = 1000.0f;
    }
    SetWorldToCameraMtx__19AglRenderTargetBaseRC4AMtx(self, &_9AMtxConst$IDENTITY);
    {
        ApeRect rect;

        SetRect(&rect, 0, 0, self->surface->width, self->surface->height);
        SetViewport__19AglRenderTargetBaseRC7ApeRect(self, &rect);
    }
    SetAspectRatio__19AglRenderTargetBasef(self, gaglGlobals.aspectRatio);
    StrncpyTerm__9ApeStringPcPCci(self->name, D_FE_001298F8, sizeof(self->name));
    ClearCallbacks(self);
    self->overrideShader = 0;
    self->fxHandler = GetFxHandler__18AglPostProcMgrBase();
}
