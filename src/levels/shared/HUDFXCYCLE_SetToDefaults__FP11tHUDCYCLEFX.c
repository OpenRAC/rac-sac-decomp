/* HUDFXCYCLE_SetToDefaults__FP11tHUDCYCLEFX -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a HUD colour-cycle effect with its default colours, range and
 * step sizes.
 */

struct tHUDCYCLEFX {
    unsigned int color0;  /* 0x00 */
    unsigned int color1;  /* 0x04 */
    float value;          /* 0x08 */
    float min;            /* 0x0C */
    float max;            /* 0x10 */
    float step_up;        /* 0x14 */
    float step_down;      /* 0x18 */
    unsigned char rising; /* 0x1C */
    char pad_1D[3];
    int mode;             /* 0x20 */
    int timer;            /* 0x24 */
};

void HUDFXCYCLE_SetToDefaults__FP11tHUDCYCLEFX(struct tHUDCYCLEFX *fx)
{
    fx->color0 = 0xFFFFFFFF;
    fx->color1 = 0x80FFFFFF;
    fx->value = 0.0f;
    fx->min = 0.0f;
    fx->max = 1.0f;
    fx->step_up = 0.05f;
    fx->step_down = 0.05f;
    fx->rising = 1;
    fx->mode = 0;
    fx->timer = 0;
}
