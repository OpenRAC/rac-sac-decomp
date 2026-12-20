/* SetProperties__13ApeEmitterDefP17AglEmitProperties -- 72 bytes. FE.REL 0x0B2F10 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x26; 4 of 18 words differ.
 * After the assignment call, retail loads the vtable into one register and
 * the hook into another, and the attempt uses the opposite pair; the load,
 * halfword adjustment and indirect call all use the swapped registers.
 * Register allocation.
 *
 * Assigns the emitter definition's properties reference through the
 * smart-pointer assignment helper and, when the stored reference is
 * non-null, calls the virtual hook of the emitter definition with the
 * this-adjusted pointer.
 *
 * Reopen with the vtable access written inline in the call expression
 * instead of a named vtable local, or with the null test performed on a
 * local copy of the properties pointer, since the differing roles look tied
 * to how long the vtable pointer is live.
 */
struct EmitterVtable {
    unsigned char prefix[0x18];
    short hook_adjustment;      /* 0x18 */
    void (*hook)(void *self);   /* 0x1C */
};

struct ApeEmitterDef {
    unsigned char pad_00[0xC];
    const struct EmitterVtable *vtable;     /* 0x0C */
    unsigned char pad_10[0x60];
    void *properties_70;                    /* 0x70 */
};

extern void *__as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(void *self, void *replacement);

void SetProperties__13ApeEmitterDefP17AglEmitProperties(struct ApeEmitterDef *self, void *properties)
{
    __as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(&self->properties_70, properties);
    if (self->properties_70 != 0) {
        const struct EmitterVtable *vtable = self->vtable;
        vtable->hook((unsigned char *)self + vtable->hook_adjustment);
    }
}
