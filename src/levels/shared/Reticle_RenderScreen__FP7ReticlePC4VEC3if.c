/* Reticle_RenderScreen__FP7ReticlePC4VEC3if -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a reticle on the screen at the given position: the animation gives the
 * size and the colours, then the main card and the optional second card are
 * queued with their own rotation.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Reticle {
    void *anim;                             /* 0x00 */
    float angle;                            /* 0x04 */
    float angle2;                           /* 0x08 */
    char pad_0C[0x10];
    unsigned int texture;                   /* 0x1C */
    unsigned int texture2;                  /* 0x20 */
} Reticle;

extern unsigned char D_L01_00254E38;

extern void func_L01_0490C8(Reticle *self);
extern void Reticle_StateHandler__FP7ReticleRfT1RUiT3(Reticle *self, float *height, float *width,
    unsigned int *color, unsigned int *color2);
extern void DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *pos, unsigned int texture,
    float width, float height, unsigned int color, float angle, int layer);

void Reticle_RenderScreen__FP7ReticlePC4VEC3if(Reticle *self, const VEC3 *pos, int layer, float scale)
{
    float height;
    float width;
    unsigned int color;
    unsigned int color2;

    if (D_L01_00254E38) {
        func_L01_0490C8(self);
        Reticle_StateHandler__FP7ReticleRfT1RUiT3(self, &height, &width, &color, &color2);
        width *= scale;
        height *= scale;
        DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(pos, self->texture, width, height, color,
            self->angle, layer);
        if (self->texture2 != 0) {
            DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(pos, self->texture2, width, height, color2,
                self->angle2, layer);
        }
    }
}
