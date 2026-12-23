/* RoboRatchetCrossbowShot_InitBlinkingLight__FP13BlinkingLightP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the blinking light carried by a crossbow dart.
 */

struct Moby;

typedef struct BlinkingLight {
    struct Moby *owner;             /* 0x00 */
    unsigned int color;             /* 0x04 */
    float width;                    /* 0x08 */
    float height;                   /* 0x0C */
    int unk_10;                     /* 0x10 */
    float unk_14;                   /* 0x14 */
    int unk_18;                     /* 0x18 */
    float unk_1C;                   /* 0x1C */
    float unk_20;                   /* 0x20 */
    int unk_24;                     /* 0x24 */
    int unk_28;                     /* 0x28 */
    float unk_2C;                   /* 0x2C */
    unsigned int material;          /* 0x30 */
} BlinkingLight;

typedef struct MaterialHandle {
    unsigned int value;             /* 0x00 */
} MaterialHandle;

extern MaterialHandle g_crossbowDart_glowMaterial2;

void RoboRatchetCrossbowShot_InitBlinkingLight__FP13BlinkingLightP4Moby(BlinkingLight *light,
                                                                        struct Moby *owner)
{
    light->width = 2.0f;
    light->height = 2.0f;
    light->owner = owner;
    light->color = 0xFF2040FF;
    light->unk_10 = 0;
    light->unk_14 = 3.0f;
    light->unk_18 = 0;
    light->unk_1C = 2.0f;
    light->unk_20 = 1.2f;
    light->unk_24 = 0;
    light->material = g_crossbowDart_glowMaterial2.value;
    light->unk_28 = 0;
    light->unk_2C = 0.4f;
}
