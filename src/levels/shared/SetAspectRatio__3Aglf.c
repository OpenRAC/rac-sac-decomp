/* SetAspectRatio__3Aglf -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the aspect ratio of the screen and notes whether it is wider than 4:3.
 */

typedef struct AglGlobals {
    char pad_00[0x10];
    float aspectRatio;                      /* 0x10 */
    char pad_14[0x0D];
    unsigned char widescreen;               /* 0x21 */
} AglGlobals;

extern AglGlobals gaglGlobals;

void SetAspectRatio__3Aglf(float ratio)
{
    gaglGlobals.aspectRatio = ratio;
    gaglGlobals.widescreen = ratio > 4.0f / 3.0f + 0.00001f;
}
