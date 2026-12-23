/* __25AglPostProcScreenWarpBase -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor of the screen warp effect: covers the whole screen with an eight
 * by eight grid, untinted and paused.
 */

typedef struct AVec2 {
    float x;
    float y;
} AVec2;


typedef struct ApeRGBA {
    unsigned char c[4];
} ApeRGBA;

typedef struct AglGlobals {
    char pad_00[4];
    unsigned short width;                   /* 0x04 */
    unsigned short height;                  /* 0x06 */
} AglGlobals;

typedef struct AglPostProcScreenWarpBase {
    unsigned char field_00;                 /* 0x0000 */
    unsigned char field_01;                 /* 0x0001 */
    const char *name;                       /* 0x0004 */
    unsigned char field_08;                 /* 0x0008 */
    unsigned int hash;                      /* 0x000C */
    const void *vtable;                     /* 0x0010 */
    void *child;                            /* 0x0014 */
    char pad_18[0x1650 - 0x18];
    unsigned char useIndirectTexturing;     /* 0x1650 */
    unsigned char gridX;                    /* 0x1651 */
    unsigned char gridY;                    /* 0x1652 */
    unsigned short indexCount;              /* 0x1654 */
    AVec2 amplitude;                        /* 0x1658 */
    AVec2 frequency;                        /* 0x1660 */
    ApeRGBA tint;                           /* 0x1668 */
    unsigned char pause;                    /* 0x166C */
    AVec2 verts[4];                         /* 0x1670 */
} AglPostProcScreenWarpBase;

extern unsigned char _vt$25AglPostProcScreenWarpBase[];
extern const ApeRGBA _12ApeRGBAConst$WHITE;
extern AglGlobals gaglGlobals;
extern const char D_FE_00129B10[];
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern void CreateGridIndices__25AglPostProcScreenWarpBase(AglPostProcScreenWarpBase *self);

static __inline__ void SetVec2(AVec2 *v, float x, float y)
{
    v->x = x;
    v->y = y;
}

static __inline__ void SetGridDim(AglPostProcScreenWarpBase *self, int x, int y)
{
    self->gridX = x;
    self->gridY = y;
    CreateGridIndices__25AglPostProcScreenWarpBase(self);
}

static __inline__ void SetName(AglPostProcScreenWarpBase *self, const char *name)
{
    self->name = name;
    self->hash = GenerateHash32__7ApeHashPCc(name);
}

AglPostProcScreenWarpBase *__25AglPostProcScreenWarpBase(AglPostProcScreenWarpBase *self)
{
    self->vtable = _vt$25AglPostProcScreenWarpBase;
    self->field_00 = 0;
    self->field_01 = 0;
    self->name = 0;
    self->field_08 = 0;
    self->child = 0;
    self->tint = _12ApeRGBAConst$WHITE;
    self->pause = 1;
    SetVec2(&self->verts[0], 0.0f, 0.0f);
    SetVec2(&self->verts[1], gaglGlobals.width, 0.0f);
    SetVec2(&self->verts[2], gaglGlobals.width, gaglGlobals.height);
    SetVec2(&self->verts[3], 0.0f, gaglGlobals.height);
    SetGridDim(self, 8, 8);
    self->useIndirectTexturing = 0;
    self->amplitude.x = self->amplitude.y = 0.0f;
    self->frequency.x = self->frequency.y = 1.0f;
    SetName(self, D_FE_00129B10);
    return self;
}
