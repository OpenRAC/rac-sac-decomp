/* SetProperties__13ApeEmitterDefP17AglEmitProperties -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes the emission properties of the definition and lets it refresh what
 * depends on them.
 */

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    int (*func)();
} VMethod;

typedef struct ApeEmitterDef {
    char pad_00[0x0C];
    const VMethod *vtbl;                    /* 0x0C */
    char pad_10[0x60];
    void *props;                            /* 0x70 */
    void *container;                        /* 0x74 */
} ApeEmitterDef;

extern void *__as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(void *self, void *props);

void SetProperties__13ApeEmitterDefP17AglEmitProperties(ApeEmitterDef *self, void *props)
{
    __as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(&self->props, props);
    if (self->props != 0)
        self->vtbl[3].func((char *)self + self->vtbl[3].delta);
}
