/* FADEOVERLAYOBJ_Update__FP12tFADEOVERLAY -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the opacity of a full-screen fade towards its target for one frame, and lowers the game
 * volume with it when the fade asks for that.
 */

typedef struct tFADEOVERLAY {
    int target;                             /* 0x00 */
    unsigned char fadeIn;                   /* 0x04 */
    unsigned char fadeOut;                  /* 0x05 */
    int alpha;                              /* 0x08 */
    unsigned int color;                     /* 0x0C */
    int hold;                               /* 0x10 */
    unsigned char fadeSound;                /* 0x14 */
} tFADEOVERLAY;

extern void GLOBALVARS_TemporarilyOverrideGlobalGameVolume__Ff(float volume);

void FADEOVERLAYOBJ_Update__FP12tFADEOVERLAY(tFADEOVERLAY *fade)
{
    fade->alpha = fade->hold == 0 ? fade->alpha - fade->fadeOut : fade->alpha + fade->fadeIn;
    if (--fade->hold < 0) {
        fade->hold = 0;
    }
    if (fade->alpha > fade->target) {
        fade->alpha = fade->target;
    }
    if (fade->alpha < 0) {
        fade->alpha = 0;
    }
    if (fade->fadeSound) {
        GLOBALVARS_TemporarilyOverrideGlobalGameVolume__Ff((float)(255 - fade->alpha) / 255.0f);
    }
}
