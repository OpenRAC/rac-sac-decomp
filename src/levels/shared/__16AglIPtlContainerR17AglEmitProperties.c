/* __16AglIPtlContainerR17AglEmitProperties -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs a particle container for a set of emission properties: takes a
 * reference to them, clears the emission state and picks the emission mode.
 */

typedef struct VEC4 {
    float x __attribute__((aligned(16)));
    float y, z, w;
} VEC4;

typedef struct AglEmitProperties {
    char pad_00[0x14];
    float field_14;                         /* 0x14 */
    char pad_18[4];
    float field_1C;                         /* 0x1C */
} AglEmitProperties;

typedef struct AglEmitPropertiesPtr {
    AglEmitProperties *object;
} AglEmitPropertiesPtr;

typedef struct AglIPtlContainer {
    AglEmitPropertiesPtr properties;        /* 0x00 */
    int field_04;                           /* 0x04 */
    float field_08;                         /* 0x08 */
    float field_0C;                         /* 0x0C */
    float field_10;                         /* 0x10 */
    float field_14;                         /* 0x14 */
    VEC4 field_20;                          /* 0x20 */
    VEC4 field_30;                          /* 0x30 */
    unsigned long long flag_0 : 1;                      /* 0x40 */
    unsigned long long flag_1 : 1;
    unsigned long long mode : 2;
    const void *vtable;                     /* 0x44 */
} AglIPtlContainer;

extern const char _vt$16AglIPtlContainer[];
extern AglEmitPropertiesPtr *__t10ApeTRefPtr1Z17AglEmitProperties(AglEmitPropertiesPtr *self);
extern AglEmitPropertiesPtr *__as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(AglEmitPropertiesPtr *self, AglEmitProperties *props);

static __inline__ void ZeroVector(VEC4 *v)
{
    v->x = v->y = v->z = 0.0f;
}

AglIPtlContainer *__16AglIPtlContainerR17AglEmitProperties(AglIPtlContainer *self, AglEmitProperties *props)
{
    int mode;

    self->vtable = _vt$16AglIPtlContainer;
    __t10ApeTRefPtr1Z17AglEmitProperties(&self->properties);
    __as__t10ApeTRefPtr1Z17AglEmitPropertiesP17AglEmitProperties(&self->properties, props);
    self->field_04 = 0;
    self->field_08 = 1.0f;
    self->field_10 = 0.0f;
    self->field_0C = 0.0f;
    self->field_14 = 0.0f;
    ZeroVector(&self->field_30);
    ZeroVector(&self->field_20);
    self->flag_0 = 1;
    self->flag_1 = 1;
    mode = 0;
    if (props->field_1C != 0.0f && props->field_14 != 0.0f) mode = 2;
    self->mode = mode;
    return self;
}
