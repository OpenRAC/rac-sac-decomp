/* Draw__16ApeLightInstance -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a translucent copy of the colour of a light of type 2; other lights do
 * nothing. The colour is built but never read.
 * Type 1 is tested first although it does nothing, like the other types.
 */

typedef struct ApeRGBA {
    unsigned char r, g, b, a;
} ApeRGBA;

typedef struct AVec3 {
    float x, y, z;
} AVec3;

typedef struct ApeLightDef {
    char pad_00[0x70];
    int type;                       /* 0x70 */
    char pad_74[0xC];
    AVec3 colour;                   /* 0x80 */
} ApeLightDef;

typedef struct ApeLightInstance {
    char pad_00[0xCC];
    ApeLightDef *def;               /* 0xCC */
} ApeLightInstance;

extern void Set__7ApeRGBAffff(ApeRGBA *self, float r, float g, float b, float a);

static __inline__ void SetColour(ApeRGBA *self, const AVec3 *colour, float alpha)
{
    Set__7ApeRGBAffff(self, colour->x, colour->y, colour->z, alpha);
}

void Draw__16ApeLightInstance(ApeLightInstance *self)
{
    ApeLightDef *def = self->def;

    switch (def->type) {
    case 1:
        break;
    case 2: {
        ApeRGBA colour;

        SetColour(&colour, &def->colour, 0.25f);
        break;
    }
    }
}
