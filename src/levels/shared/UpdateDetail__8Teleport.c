/* UpdateDetail__8Teleport -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the scrolling detail layer of the effect.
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

extern unsigned int g_detail_mat;
extern float uOffset;
extern void DrawCommon__8TeleportUiUiUiffff(Teleport *self, unsigned int material,
                                            unsigned int topColor, unsigned int bottomColor,
                                            float halfWidth, float vOffset, float top,
                                            float bottom);

void UpdateDetail__8Teleport(Teleport *self)
{
    DrawCommon__8TeleportUiUiUiffff(self, g_detail_mat, 0x66FFFF, 0xBB77EEEE, self->size, uOffset,
                                    self->config->height, 0.0f);
}
