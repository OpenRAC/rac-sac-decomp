/* BlasterShared_InitBlasterGlow__FP15BlasterGlowVars -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the eight glows, the glow mode and its timer.
 */

typedef struct BlasterGlowVars {
    void *glows[8];                 /* 0x00 */
    float timer;                    /* 0x20 */
    unsigned char mode;             /* 0x24 */
} BlasterGlowVars;

void BlasterShared_InitBlasterGlow__FP15BlasterGlowVars(BlasterGlowVars *self)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        self->glows[i] = 0;
    }
    self->timer = 0.0f;
    self->mode = 0;
}
