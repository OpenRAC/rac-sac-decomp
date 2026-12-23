/* _$_24AglPostProcContainerBase -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor of the post-process container base: destroys the screen warp, the
 * mask and the five simple effects it holds, in reverse order of declaration,
 * then frees the object when asked to.
 */
typedef struct {
    char pad_00[0x10];
    const void *vtable;         /* 0x10 */
} AglIPostProc;

typedef struct {
    char pad_00[0x20];
    AglIPostProc effect_20;     /* 0x0020 */
    char pad_34[0x2C];
    AglIPostProc effect_60;     /* 0x0060 */
    char pad_74[0x1C];
    AglIPostProc effect_90;     /* 0x0090 */
    char pad_A4[0x2C];
    AglIPostProc effect_D0;     /* 0x00D0 */
    char pad_E4[0x08];
    AglIPostProc effect_EC;     /* 0x00EC */
    char pad_100[0x0C];
    char mask[0x38];            /* 0x010C */
    char screenWarp[0x1690];    /* 0x0144 */
    const void *vtable;         /* 0x17D4 */
} AglPostProcContainerBase;

extern const char _vt$24AglPostProcContainerBase[];
extern const char _vt$12AglIPostProc[];
extern void _$_25AglPostProcScreenWarpBase(void *self, int in_charge);
extern void _$_19AglPostProcMaskBase(void *self, int in_charge);
extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);

static __inline__ void DestroyEffect(AglIPostProc *effect)
{
    effect->vtable = _vt$12AglIPostProc;
}

void _$_24AglPostProcContainerBase(AglPostProcContainerBase *self, int in_charge)
{
    self->vtable = _vt$24AglPostProcContainerBase;
    _$_25AglPostProcScreenWarpBase(self->screenWarp, 2);
    _$_19AglPostProcMaskBase(self->mask, 2);
    DestroyEffect(&self->effect_EC);
    DestroyEffect(&self->effect_D0);
    DestroyEffect(&self->effect_90);
    DestroyEffect(&self->effect_60);
    DestroyEffect(&self->effect_20);
    if (in_charge & 1) {
        _Free__6ApeMemPv10ApeMemPool(self, 0);
    }
}
