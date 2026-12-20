/* _$_13ApeEmitterDef -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the emitter definition: restores the emitter vtable,
 * releases the properties and container references, then runs the base
 * definition destructor.
 */

typedef struct ApeEmitterDef {
    char pad_000[0x0C];         /* 0x000 */
    void *vptr;                 /* 0x00C */
    char pad_010[0x60];         /* 0x010 */
    char ref_props[0x04];       /* 0x070 */
    char ref_container[0x04];   /* 0x074 */
} ApeEmitterDef;

extern char _vt$13ApeEmitterDef[];
extern void SetProperties__13ApeEmitterDefP17AglEmitProperties(ApeEmitterDef *self, void *props);
extern void SetContainer__13ApeEmitterDefP16AglIPtlContainer(ApeEmitterDef *self, void *container);
extern void _$_t10ApeTRefPtr1Z16AglIPtlContainer(void *ref, int in_charge);
extern void _$_t10ApeTRefPtr1Z17AglEmitProperties(void *ref, int in_charge);
extern void _$_11ApeIDefBase(ApeEmitterDef *self, int in_charge);

void _$_13ApeEmitterDef(ApeEmitterDef *self, int in_charge)
{
    self->vptr = _vt$13ApeEmitterDef;
    SetProperties__13ApeEmitterDefP17AglEmitProperties(self, 0);
    SetContainer__13ApeEmitterDefP16AglIPtlContainer(self, 0);
    _$_t10ApeTRefPtr1Z16AglIPtlContainer(self->ref_container, 2);
    _$_t10ApeTRefPtr1Z17AglEmitProperties(self->ref_props, 2);
    _$_11ApeIDefBase(self, in_charge);
}
