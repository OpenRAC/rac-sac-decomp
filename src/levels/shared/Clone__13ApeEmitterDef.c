/* Clone__13ApeEmitterDef -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes a copy of an emitter definition: creates a new definition, copies the
 * base data, clones the emitter properties, and hands the new definition the
 * same container as the original. Returns the new definition.
 */

typedef struct ApeEmitterDef {
    unsigned char pad_00[0x70];
    void *props;                        /* 0x70 */
    void *container;                    /* 0x74 */
} ApeEmitterDef;

typedef struct ContainerSource {
    unsigned char pad_00[0x20];
    short objOffset;                    /* 0x20 */
    void *(*getContainer)(void *obj);   /* 0x24 */
} ContainerSource;

typedef struct ContainerOwner {
    unsigned char pad_00[0x44];
    ContainerSource *source;            /* 0x44 */
} ContainerOwner;

typedef struct EmitPropertiesHeader {
    unsigned short refs;                /* 0x00 */
} EmitPropertiesHeader;

extern ApeEmitterDef *Create__16ApeEmitterDefMgrP17AglEmitPropertiesP16AglIPtlContainer(void *props, void *container);
extern void Copy__11ApeIDefBaseRC11ApeIDefBase(void *dst, const void *src);
extern void *Clone__17AglEmitProperties(void *props);
extern void SetProperties__13ApeEmitterDefP17AglEmitProperties(ApeEmitterDef *self, void *props);
extern void SetContainer__13ApeEmitterDefP16AglIPtlContainer(ApeEmitterDef *self, void *container);
extern void __as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(void *self, void *props);

ApeEmitterDef *Clone__13ApeEmitterDef(ApeEmitterDef *self)
{
    ApeEmitterDef *copy;
    void *props;
    void *container;

    copy = Create__16ApeEmitterDefMgrP17AglEmitPropertiesP16AglIPtlContainer(0, 0);
    Copy__11ApeIDefBaseRC11ApeIDefBase(copy, self);
    props = Clone__17AglEmitProperties(self->props);
    SetProperties__13ApeEmitterDefP17AglEmitProperties(copy, props);
    ((EmitPropertiesHeader *)copy->props)->refs--;
    {
        ContainerOwner *owner = (ContainerOwner *)self->container;

        container = owner->source->getContainer((char *)owner + owner->source->objOffset);
    }
    SetContainer__13ApeEmitterDefP16AglIPtlContainer(copy, container);
    __as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(copy->container, copy->props);
    return copy;
}
