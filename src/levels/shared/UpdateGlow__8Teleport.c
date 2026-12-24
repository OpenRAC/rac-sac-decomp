/* UpdateGlow__8Teleport -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the glow layer of the effect, its lower edge fading in.
 */

typedef struct TeleportConfig {
    char pad_00[0xC];
    float height;                   /* 0x0C */
} TeleportConfig;

typedef struct Teleport {
    char pad_00[0xC];
    TeleportConfig *config;         /* 0x0C */
    float size;                     /* 0x10 */
} Teleport;

extern unsigned int g_glow_mat;
extern unsigned int SetGlowAlpha__8TeleportUi(Teleport *self, unsigned int color);
extern void DrawCommon__8TeleportUiUiUiffff(Teleport *self, unsigned int material,
                                            unsigned int topColor, unsigned int bottomColor,
                                            float halfWidth, float vOffset, float top,
                                            float bottom);

void UpdateGlow__8Teleport(Teleport *self)
{
    unsigned int color = SetGlowAlpha__8TeleportUi(self, 0xEECCCC);

    DrawCommon__8TeleportUiUiUiffff(self, g_glow_mat, 0x7777, color, self->size, 0.0f,
                                    self->config->height, 0.0f);
}
