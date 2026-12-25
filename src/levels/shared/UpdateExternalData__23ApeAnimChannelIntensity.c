/* UpdateExternalData__23ApeAnimChannelIntensity -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the square root of the animated intensity in the light definition when it has changed.
 */

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void *func;
} VMethod;

/* Square root as the engine's math library takes it, without the check and the fallback call of sqrtf. */
static __inline__ float EeSqrt(float x)
{
    float r;

    __asm__ __volatile__("nop\n\tnop\n\tsqrt.s %0,%1" : "=f"(r) : "f"(x));
    return r;
}

typedef struct ApeAnimChannel {
    char pad_00[0xC];
    unsigned char dirty;            /* 0x0C */
    char pad_0D[0x1F];
    const VMethod *vtable;          /* 0x2C */
    char pad_30[4];
    void *target;                   /* 0x34 */
} ApeAnimChannel;

typedef struct ApeLightDef {
    char pad_00[0x90];
    float intensity;                /* 0x90 */
} ApeLightDef;

extern ApeLightDef *ApeBaseObjCast__H1Z11ApeLightDef_Pv15ApeEBaseObjType_PX01(void *object, int type);

static __inline__ void GetValue(ApeAnimChannel *self, float *value)
{
    const VMethod *method = &self->vtable[3];

    ((void (*)(void *, float *))method->func)((char *)self + method->delta, value);
}

static __inline__ void SetIntensity(ApeLightDef *light, float intensity)
{
    light->intensity = EeSqrt(intensity);
}

void UpdateExternalData__23ApeAnimChannelIntensity(ApeAnimChannel *self)
{
    if (self->dirty) {
        float value;
        ApeLightDef *light = ApeBaseObjCast__H1Z11ApeLightDef_Pv15ApeEBaseObjType_PX01(self->target, 0x12);

        GetValue(self, &value);
        SetIntensity(light, value);
        self->dirty = 0;
    }
}
