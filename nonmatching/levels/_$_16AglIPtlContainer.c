/* _$_16AglIPtlContainer -- 96 bytes. FE.REL 0x0753F0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x20; 2 of 24 words differ.
 * Only the placement of two instructions differs: retail loads the zero
 * argument before the assignment call and puts the vtable store in a later
 * delay slot, while the attempt does the reverse. Instruction scheduling
 * class.
 *
 * Destructor for the particle container. It stores the class vtable,
 * assigns null to the emit-properties reference, runs that reference's
 * destructor with in-charge value 2, and frees the object when the delete
 * flag is set.
 *
 * Reopen with the vtable store moved after the assignment call in source
 * order, or the null written through a local, to change how the scheduler
 * fills the call delay slot.
 */
typedef struct AglIPtlContainer {
    char pad00[0x44];
    const void *vtable44;       /* 0x44 */
} AglIPtlContainer;

extern char _vt$16AglIPtlContainer[];
extern void __as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(void *self, void *value);
extern void _$_t10ApeTRefPtr1Z17AglEmitProperties(void *self, int in_charge);
extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);

void _$_16AglIPtlContainer(AglIPtlContainer *self, int flags)
{
    self->vtable44 = _vt$16AglIPtlContainer;
    __as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(self, 0);
    _$_t10ApeTRefPtr1Z17AglEmitProperties(self, 2);
    if (flags & 1)
        _Free__6ApeMemPv10ApeMemPool(self, 0);
}
