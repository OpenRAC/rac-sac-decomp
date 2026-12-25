/* UpdateExternalData__24ApeAnimChannelLightColor -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a changed color key to the light definition the channel drives,
 * after rounding it to a packed color, and clears the change flag. The aligned
 * copy of the key is stored but never read back.
 */

typedef struct AVec4 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec4;

typedef struct ApeRGBA {
    unsigned char r, g, b, a;
} ApeRGBA;

typedef struct ApeLightDef {
    char pad_00[0x80];
    AVec4 colour;                   /* 0x80 */
} ApeLightDef;

struct ApeAnimChannelLightColor;

typedef struct ChannelVtable {
    char pad_00[0x18];
    short getKeyAdjustment;         /* 0x18 */
    void (*getKey)(void *self, float *key); /* 0x1C */
} ChannelVtable;

typedef struct ApeAnimChannelLightColor {
    char pad_00[0xC];
    unsigned char dirty;            /* 0x0C */
    char pad_0D[0x1F];
    const ChannelVtable *vtable;    /* 0x2C */
    char pad_30[0x20];
    void *light;                    /* 0x50 */
} ApeAnimChannelLightColor;

extern ApeLightDef *ApeBaseObjCast__H1Z11ApeLightDef_Pv15ApeEBaseObjType_PX01(void *obj, int type);
extern void Set__7ApeRGBAffff(ApeRGBA *self, float r, float g, float b, float a);

static __inline__ void SetColour(AVec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

void UpdateExternalData__24ApeAnimChannelLightColor(ApeAnimChannelLightColor *self)
{
    if (self->dirty) {
        ApeLightDef *light = ApeBaseObjCast__H1Z11ApeLightDef_Pv15ApeEBaseObjType_PX01(self->light, 0x12);
        float key[4];
        AVec4 colour;
        ApeRGBA packed;

        self->vtable->getKey((char *)self + self->vtable->getKeyAdjustment, key);
        colour.x = key[0];
        colour.y = key[1];
        colour.z = key[2];
        colour.w = key[3];
        Set__7ApeRGBAffff(&packed, colour.x, colour.y, colour.z, colour.w);
        SetColour(&light->colour, packed.r * (1.0f / 255.0f), packed.g * (1.0f / 255.0f), packed.b * (1.0f / 255.0f));
        self->dirty = 0;
    }
}
