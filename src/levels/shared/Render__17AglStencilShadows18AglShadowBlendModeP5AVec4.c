/* Render__17AglStencilShadows18AglShadowBlendModeP5AVec4 -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the shadows over the frame in the given blend mode, with the given colour
 * or, without one, with the colour and strength of the object.
 */

typedef struct AVec4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} AVec4;

typedef struct AglStencilShadows {
    char pad_00[0x34];
    unsigned char color[4];         /* 0x34 */
    float intensity;                /* 0x38 */
} AglStencilShadows;

typedef enum AglShadowBlendMode {
    BLEND_DEFAULT,
    BLEND_ADD,
    BLEND_MIX
} AglShadowBlendMode;

extern unsigned char s_1bitAlphaMethod;

extern void Render_1Bit__17AglStencilShadowsUlPA3_i(AglStencilShadows *self, unsigned long blend,
                                                    const int *color);
extern void Render_RGB__17AglStencilShadowsUlPA3_i(AglStencilShadows *self, unsigned long blend,
                                                   const int *color);

/* Converts a byte colour, dimmed by the intensity, to the given ranges. */
static __inline__ void ScaleColor(int *out, const unsigned char *color, float intensity,
                                  float scale, float alphaScale)
{
    out[0] = (int)(color[0] * (1.0f / 255.0f) * intensity * scale);
    out[1] = (int)(color[1] * (1.0f / 255.0f) * intensity * scale);
    out[2] = (int)(color[2] * (1.0f / 255.0f) * intensity * scale);
    out[3] = (int)(color[3] * (1.0f / 255.0f) * alphaScale);
}

void Render__17AglStencilShadows18AglShadowBlendModeP5AVec4(AglStencilShadows *self, int mode,
                                                            const AVec4 *color)
{
    int rgba[4];
    unsigned long blend = 0x42;
    float scale;

    switch (mode) {
    case BLEND_DEFAULT:
        break;
    case BLEND_MIX:
        blend = 0x44;
        break;
    case BLEND_ADD:
        blend = 0x48;
        break;
    }
    scale = s_1bitAlphaMethod ? 255.0f : 128.0f;
    if (color != 0) {
        rgba[0] = (int)(color->x * scale);
        rgba[1] = (int)(color->y * scale);
        rgba[2] = (int)(color->z * scale);
        rgba[3] = (int)(color->w * 128.0f);
    } else {
        ScaleColor(rgba, self->color, self->intensity, scale, 128.0f);
    }
    if (s_1bitAlphaMethod) {
        Render_1Bit__17AglStencilShadowsUlPA3_i(self, blend, rgba);
    } else {
        Render_RGB__17AglStencilShadowsUlPA3_i(self, blend, rgba);
    }
}
