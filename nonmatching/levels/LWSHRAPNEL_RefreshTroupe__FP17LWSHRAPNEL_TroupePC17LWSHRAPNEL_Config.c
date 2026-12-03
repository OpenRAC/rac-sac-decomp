/* LEVEL1.REL 0x0B6348, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0B6358 (40 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/levels/shared/LEVEL_01_036648.c
 */

typedef struct {
    float width;
    float height;
} Dimensions;

typedef struct {
    char pad_00[0x1C];
    const Dimensions *dimensions;
    char pad_20[0x0C];
    float inverse_width;
    float aspect_ratio;
} Projection;

void LWSHRAPNEL_RefreshTroupe__FP17LWSHRAPNEL_TroupePC17LWSHRAPNEL_Config(void *object, void *values)
{
    Projection *projection = object;
    const Dimensions *dimensions = values;
    float width = dimensions->width;

    projection->dimensions = dimensions;
    projection->inverse_width = 1.0f / width;
    projection->aspect_ratio = width / dimensions->height;
}
