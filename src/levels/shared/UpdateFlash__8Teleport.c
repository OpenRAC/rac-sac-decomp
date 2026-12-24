/* UpdateFlash__8Teleport -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the flash layer of the effect, which stretches upwards and
 * downwards as the effect grows.
 */

typedef struct Teleport {
    char pad_00[0x10];
    float size;                     /* 0x10 */
} Teleport;

extern unsigned int g_flash_mat;
extern void DrawCommon__8TeleportUiUiUiffff(Teleport *self, unsigned int material,
                                            unsigned int topColor, unsigned int bottomColor,
                                            float halfWidth, float vOffset, float top,
                                            float bottom);

void UpdateFlash__8Teleport(Teleport *self)
{
    float size = (self->size - 0.75f) * 7.0f;

    DrawCommon__8TeleportUiUiUiffff(self, g_flash_mat, 0x88DDFFFF, 0x99FFFFFF, size, 0.0f,
                                    size + 0.6f, 0.6f - size);
}
