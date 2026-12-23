/* __14AglTextureBase -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor of the texture base: sets up the base object and the texture it holds,
 * then takes the next sort number.
 */

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void *(*func)();
} VMethod;

typedef struct ApeBaseObj {
    short refCount;                         /* 0x00 */
    unsigned int type : 6;                  /* 0x02 */
    unsigned int id : 22;                   /* 0x04 */
    unsigned int flags : 4;
    void *tag;                              /* 0x08 */
    const VMethod *vtbl;                    /* 0x0C */
} ApeBaseObj;

typedef struct AglTextureBase {
    ApeBaseObj base;                        /* 0x00 */
    char name[0x20];                        /* 0x10 */
    unsigned int hash;                      /* 0x30 */
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
    char texture[0x78];                     /* 0x38 */
    int unk_B0;                             /* 0xB0 */
    int sortID;                             /* 0xB4 */
    unsigned short minFilter;               /* 0xB8 */
    unsigned short magFilter;               /* 0xBA */
    unsigned short mipFilter;               /* 0xBC */
    unsigned short wrapU;                   /* 0xBE */
    unsigned short wrapV;                   /* 0xC0 */
    unsigned short wrapW;                   /* 0xC2 */
    unsigned short changed;                 /* 0xC4 */
} AglTextureBase;

/* The static members of the base class. */
typedef struct ApeBaseObjStatics {
    unsigned int uniqueID;
} ApeBaseObjStatics;

extern ApeBaseObjStatics _10ApeBaseObj$s_uniqueID;
extern int _14AglTextureBase$s_sortID;
extern const VMethod _vt$10ApeBaseObj[];
extern const VMethod _vt$14AglTextureBase[];
extern void *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void **self, void *tag);
extern void *__10AgxTexture(void *self);
extern void Reset__14AglTextureBase(AglTextureBase *self);

static __inline__ void ConstructBaseObj(ApeBaseObj *self, int type)
{
    self->refCount = 1;
    self->vtbl = _vt$10ApeBaseObj;
    self->type = type;
    self->id = ++_10ApeBaseObj$s_uniqueID.uniqueID;
    self->flags = 0;
    __t10ApeTRefPtr1Z6ApeTagP6ApeTag(&self->tag, 0);
}

AglTextureBase *__14AglTextureBase(AglTextureBase *self)
{
    ConstructBaseObj(&self->base, 1);
    self->base.vtbl = _vt$14AglTextureBase;
    __10AgxTexture(self->texture);
    Reset__14AglTextureBase(self);
    self->sortID = _14AglTextureBase$s_sortID++;
    return self;
}
