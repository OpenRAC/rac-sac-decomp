/* _$_17AglEmitProperties -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor: drops the references to the particle components, releases the
 * render object when the type owns one, then destroys the members and frees
 * the object on request.
 */

typedef struct RefPointer {
    void *object;               /* 0x00 */
} RefPointer;

struct AglRenderObj;

typedef struct AglRenderObjVtbl {
    char pad_00[0x10];                          /* 0x00 */
    short release_delta;                        /* 0x10 */
    short release_index;                        /* 0x12 */
    void (*release)(void *self);                /* 0x14 */
} AglRenderObjVtbl;

typedef struct AglRenderObj {
    char pad_00[0xC];           /* 0x00 */
    AglRenderObjVtbl *vtable;   /* 0x0C */
} AglRenderObj;

typedef struct AglEmitProperties {
    char pad_00[0x3C];          /* 0x00 */
    int renderType;             /* 0x3C */
    AglRenderObj *renderObj;    /* 0x40 */
    char pad_44[0x10];          /* 0x44 */
    RefPointer init;            /* 0x54 */
    RefPointer colorTable;      /* 0x58 */
    RefPointer scaleTable;      /* 0x5C */
    RefPointer mover;           /* 0x60 */
    RefPointer rotator;         /* 0x64 */
    RefPointer uvAnim;          /* 0x68 */
    RefPointer constrainer;     /* 0x6C */
} AglEmitProperties;

extern RefPointer *__as__t10ApeTRefPtr1Z11AglIPtlInitP11AglIPtlInit(RefPointer *self, void *object);
extern RefPointer *__as__t10ApeTRefPtr1Z16AglPtlColorTableP16AglPtlColorTable(RefPointer *self, void *object);
extern RefPointer *__as__t10ApeTRefPtr1Z16AglPtlScaleTableP16AglPtlScaleTable(RefPointer *self, void *object);
extern RefPointer *__as__t10ApeTRefPtr1Z11AglPtlMoverP11AglPtlMover(RefPointer *self, void *object);
extern RefPointer *__as__t10ApeTRefPtr1Z13AglPtlRotatorP13AglPtlRotator(RefPointer *self, void *object);
extern RefPointer *__as__t10ApeTRefPtr1Z12AglPtlUVAnimP12AglPtlUVAnim(RefPointer *self, void *object);
extern RefPointer *__as__t10ApeTRefPtr1Z17AglPtlConstrainerP17AglPtlConstrainer(RefPointer *self, void *object);
extern void _$_t10ApeTRefPtr1Z11AglIPtlInit(RefPointer *self, int flags);
extern void _$_t10ApeTRefPtr1Z16AglPtlColorTable(RefPointer *self, int flags);
extern void _$_t10ApeTRefPtr1Z16AglPtlScaleTable(RefPointer *self, int flags);
extern void _$_t10ApeTRefPtr1Z11AglPtlMover(RefPointer *self, int flags);
extern void _$_t10ApeTRefPtr1Z13AglPtlRotator(RefPointer *self, int flags);
extern void _$_t10ApeTRefPtr1Z12AglPtlUVAnim(RefPointer *self, int flags);
extern void _$_t10ApeTRefPtr1Z17AglPtlConstrainer(RefPointer *self, int flags);
extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);

static __inline__ int GetRenderType(const AglEmitProperties *self)
{
    return self->renderType;
}

void _$_17AglEmitProperties(AglEmitProperties *self, int flags)
{
    __as__t10ApeTRefPtr1Z11AglIPtlInitP11AglIPtlInit(&self->init, 0);
    __as__t10ApeTRefPtr1Z16AglPtlColorTableP16AglPtlColorTable(&self->colorTable, 0);
    __as__t10ApeTRefPtr1Z16AglPtlScaleTableP16AglPtlScaleTable(&self->scaleTable, 0);
    __as__t10ApeTRefPtr1Z11AglPtlMoverP11AglPtlMover(&self->mover, 0);
    __as__t10ApeTRefPtr1Z13AglPtlRotatorP13AglPtlRotator(&self->rotator, 0);
    __as__t10ApeTRefPtr1Z12AglPtlUVAnimP12AglPtlUVAnim(&self->uvAnim, 0);
    __as__t10ApeTRefPtr1Z17AglPtlConstrainerP17AglPtlConstrainer(&self->constrainer, 0);
    if (GetRenderType(self) == 0 || GetRenderType(self) == 1) {
        AglRenderObj *obj = self->renderObj;

        if (obj != 0) {
            obj->vtable->release((char *)obj + obj->vtable->release_delta);
            self->renderObj = 0;
        }
    }
    _$_t10ApeTRefPtr1Z17AglPtlConstrainer(&self->constrainer, 2);
    _$_t10ApeTRefPtr1Z12AglPtlUVAnim(&self->uvAnim, 2);
    _$_t10ApeTRefPtr1Z13AglPtlRotator(&self->rotator, 2);
    _$_t10ApeTRefPtr1Z11AglPtlMover(&self->mover, 2);
    _$_t10ApeTRefPtr1Z16AglPtlScaleTable(&self->scaleTable, 2);
    _$_t10ApeTRefPtr1Z16AglPtlColorTable(&self->colorTable, 2);
    _$_t10ApeTRefPtr1Z11AglIPtlInit(&self->init, 2);
    if (flags & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
