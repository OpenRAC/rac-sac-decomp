/* _$_16AglIPtlContainer -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys a particle container: lets go of the emitter properties it shares and frees
 * the object if asked.
 */

typedef struct AglEmitProperties AglEmitProperties;

typedef struct AglEmitPropertiesPtr {
    AglEmitProperties *object;
} AglEmitPropertiesPtr;

typedef struct AglIPtlContainer {
    AglEmitPropertiesPtr properties;        /* 0x00 */
    char pad_04[0x40];
    const void *vtable;             /* 0x44 */
} AglIPtlContainer;

extern const char _vt$16AglIPtlContainer[];

extern AglEmitPropertiesPtr *__as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(
    AglEmitPropertiesPtr *self, AglEmitProperties *object);

extern void _$_t10ApeTRefPtr1Z17AglEmitProperties(AglEmitPropertiesPtr *self, int inCharge);
extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);

void _$_16AglIPtlContainer(AglIPtlContainer *self, int inCharge)
{
    self->vtable = _vt$16AglIPtlContainer;
    __as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(&self->properties, 0);
    _$_t10ApeTRefPtr1Z17AglEmitProperties(&self->properties, 2);
    if (inCharge & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
