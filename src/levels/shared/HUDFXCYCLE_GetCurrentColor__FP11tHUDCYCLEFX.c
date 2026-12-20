/* HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/FRONTEND_011FD8.c (commit 3470a58cb).
 */

typedef struct {
    unsigned int from;
    unsigned int to;
    float t;
} Blend;

extern unsigned int fptoui(float value);

unsigned int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(const Blend *blend)
{
    float t;
    unsigned int from;
    unsigned int to;
    unsigned int output;
    int channel;

    t = blend->t;
    from = blend->from;
    to = blend->to;
    output = fptoui(t * (float)(int)(((to >> 24) - (from >> 24))) + (float)(int)(from >> 24)) << 24;
    channel = (from >> 16) & 0xFF;
    output |= fptoui(t * (float)(int)(((to >> 16) & 0xFF) - channel) + (float)channel) << 16;
    channel = (from >> 8) & 0xFF;
    output |= fptoui(t * (float)(int)(((to >> 8) & 0xFF) - channel) + (float)channel) << 8;
    output |= fptoui(t * (float)(int)((to & 0xFF) - (from & 0xFF)) + (float)(int)(from & 0xFF));
    return output;
}
