/* RenderBgd__13AglLoadScreen -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the background texture, when there is one, over the whole screen.
 */

typedef struct AVec4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} AVec4;

typedef struct AgxTexture {
    char pad_00[0x78];
} AgxTexture;

typedef struct AglTexture {
    char pad_00[0x38];
    AgxTexture texture;             /* 0x38 */
} AglTexture;

typedef struct AglLoadScreen {
    AglTexture *background;         /* 0x00 */
} AglLoadScreen;

extern void RenderRect__13AglLoadScreenRC5AVec4T1R10AgxTextureb(AglLoadScreen *self, const AVec4 *topLeft, const AVec4 *bottomRight, AgxTexture *texture, int opaque);

static __inline__ AVec4 *Set(AVec4 *self, float x, float y, float z, float w)
{
    self->x = x;
    self->y = y;
    self->z = z;
    self->w = w;
    return self;
}

void RenderBgd__13AglLoadScreen(AglLoadScreen *self)
{
    if (self->background) {
        AVec4 topLeft;
        AVec4 bottomRight;

        Set(&topLeft, 0.0f, 0.0f, 0.0f, 0.0f);
        Set(&bottomRight, 1.0f, 1.0f, 1.0f, 1.0f);
        RenderRect__13AglLoadScreenRC5AVec4T1R10AgxTextureb(self, &topLeft, &bottomRight, &self->background->texture, 1);
    }
}
