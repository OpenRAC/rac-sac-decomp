/* Reset__6AglFog -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the fog off and restores its default colour and distance.
 */

typedef struct ApeRGBA {
    unsigned char c[4];
} ApeRGBA;

typedef struct AglFog {
    unsigned char enabled;                  /* 0x00 */
    unsigned char field_01;                 /* 0x01 */
    ApeRGBA color;                          /* 0x02 */
    char pad_06[0x6];
    float distance;                         /* 0x0C */
} AglFog;

extern ApeRGBA _12ApeRGBAConst$BLACK;

void Reset__6AglFog(AglFog *self)
{
    self->enabled = 0;
    self->color = _12ApeRGBAConst$BLACK;
    self->distance = 50.0f;
    self->field_01 = 1;
}
