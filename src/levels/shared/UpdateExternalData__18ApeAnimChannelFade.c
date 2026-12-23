/* UpdateExternalData__18ApeAnimChannelFade -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When the channel is dirty, fetches its current fade value through a virtual
 * method, writes it as an 8-bit alpha into the target instance's packed
 * render word, and clears the dirty flag.
 */

typedef struct ApeAnimChannelFadeVtable {
    char pad_00[0x18];
    short delta;                    /* 0x18 */
    short index;                    /* 0x1A */
    void (*getValue)(void *self, float *value); /* 0x1C */
} ApeAnimChannelFadeVtable;

typedef struct ApeAnimChannelFade {
    char pad_00[0xC];
    unsigned char dirty;            /* 0x0C */
    char pad_0D[0x1F];
    ApeAnimChannelFadeVtable *vtable; /* 0x2C */
    char pad_30[4];
    void *target;                   /* 0x34 */
} ApeAnimChannelFade;

typedef struct ApeInstance {
    char pad_00[0xA0];
    unsigned long long pad_bits : 41; /* 0xA0 */
    unsigned long long alpha : 8;
} ApeInstance;

extern ApeInstance *ApeBaseObjCastInstance__H1Z11ApeInstance_Pv_PX01(void *p);

void UpdateExternalData__18ApeAnimChannelFade(ApeAnimChannelFade *self)
{
    float value;
    ApeInstance *instance;

    if (self->dirty) {
        self->vtable->getValue((char *)self + self->vtable->delta, &value);
        instance = ApeBaseObjCastInstance__H1Z11ApeInstance_Pv_PX01(self->target);
        instance->alpha = (int)(value * 255.0f);
        self->dirty = 0;
    }
}
