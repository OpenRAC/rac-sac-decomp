/* _$_19AglRenderTargetBase -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys a render target: deletes its view, drops the count of
 * post-process effect handlers, releases its attached buffer and destroys
 * the base object.
 */

typedef struct VMethod {
    short delta;                /* 0x00 */
    short index;                /* 0x02 */
    void *func;                 /* 0x04 */
} VMethod;

typedef struct TargetView {
    char pad_0000[0x17D4];
    const VMethod *vtbl;        /* 0x17D4 */
} TargetView;

typedef struct ApeBaseObj {
    short refCount;             /* 0x00 */
    unsigned int flags;         /* 0x04 */
    void *tag;                  /* 0x08 */
    const VMethod *vtbl;        /* 0x0C */
} ApeBaseObj;

typedef struct AglRenderTargetBase {
    ApeBaseObj base;            /* 0x00 */
    char pad_10[0xD4];
    ApeBaseObj *buffer;         /* 0xE4 */
    char pad_E8[0x10];
    TargetView *view;           /* 0xF8 */
} AglRenderTargetBase;

typedef void (*DestroyFn)(void *self, int flags);
typedef void (*ReleaseFn)(void *self);

extern const VMethod _vt$19AglRenderTargetBase[];
extern unsigned char _18AglPostProcMgrBase$s_numOfFxHandlers;

extern void _$_10ApeBaseObj(void *self, int flags);

void _$_19AglRenderTargetBase(AglRenderTargetBase *self, int flags)
{
    TargetView *view;
    ApeBaseObj *buffer;

    self->base.vtbl = _vt$19AglRenderTargetBase;
    view = self->view;
    if (view != 0) {
        const VMethod *destroy = &view->vtbl[3];

        ((DestroyFn)destroy->func)((char *)view + destroy->delta, 3);
    }
    _18AglPostProcMgrBase$s_numOfFxHandlers--;
    buffer = self->buffer;
    if (buffer != 0) {
        const VMethod *release = &buffer->vtbl[2];

        ((ReleaseFn)release->func)((char *)buffer + release->delta);
        self->buffer = 0;
    }
    _$_10ApeBaseObj(self, flags);
}
