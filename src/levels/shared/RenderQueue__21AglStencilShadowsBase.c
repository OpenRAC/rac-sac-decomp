/* RenderQueue__21AglStencilShadowsBase -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds and draws the shadow volumes of all casters queued in this frame. The buffers
 * for them are allocated on first use.
 */

typedef struct AglShadowRenderingElem {
    char pad_00[0x60];
} AglShadowRenderingElem;

/* One virtual method: the adjustment of the object, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct AglStencilShadowsBase {
    void *vertices;                 /* 0x00 */
    char pad_04[0x2C];
    void *skinBuffer;               /* 0x30 */
    char pad_34[0x14];
    const VMethod *vtable;          /* 0x48 */
} AglStencilShadowsBase;

extern unsigned short _21AglStencilShadowsBase$s_numOfRenderingShadowCasters;
extern AglShadowRenderingElem _21AglStencilShadowsBase$s_shadowRenderingQueue[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void CreateShadowVolume__21AglStencilShadowsBaseRC22AglShadowRenderingElem(
    AglStencilShadowsBase *self, const AglShadowRenderingElem *elem);

#define VIRTUAL_FUNC(self, slot) (self)->vtable[slot].func
#define VIRTUAL_THIS(self, slot) ((char *)(self) + (self)->vtable[slot].delta)

void RenderQueue__21AglStencilShadowsBase(AglStencilShadowsBase *self)
{
    if (_21AglStencilShadowsBase$s_numOfRenderingShadowCasters != 0) {
        unsigned char i;

        if (self->vertices == 0) {
            self->vertices = _Alloc__6ApeMemUi10ApeMemPooli(0xC000, 0, 16);
            self->skinBuffer = _Alloc__6ApeMemUi10ApeMemPooli(0x400, 0, 16);
        }
        VIRTUAL_FUNC(self, 5)(VIRTUAL_THIS(self, 5));
        for (i = 0; i < _21AglStencilShadowsBase$s_numOfRenderingShadowCasters; i++) {
            CreateShadowVolume__21AglStencilShadowsBaseRC22AglShadowRenderingElem(
                self, &_21AglStencilShadowsBase$s_shadowRenderingQueue[i]);
        }
        VIRTUAL_FUNC(self, 8)(VIRTUAL_THIS(self, 8), 0, 0);
        VIRTUAL_FUNC(self, 9)(VIRTUAL_THIS(self, 9));
    }
}
