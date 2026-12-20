/* BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the current stream texture into the given bounding box; returns 1
 * when a box was supplied and 0 otherwise.
 */

struct AglTexture;
struct DrawObjManager;
struct HUD_BoundingBox16;

extern struct DrawObjManager *_14DrawObjManager$s_singletonInstance;
extern struct AglTexture *GetCurrentStreamTexture__14DrawObjManagerUi(struct DrawObjManager *self, unsigned int index);
extern void HUD_DrawTextureSimpleArea__FP10AglTextureP17HUD_BoundingBox16Ui(struct AglTexture *texture, struct HUD_BoundingBox16 *box, unsigned int arg);

int BACKG_TEXTSTREAMER_DrawSlot__FUiP17HUD_BoundingBox16Ui(unsigned int index, struct HUD_BoundingBox16 *box, unsigned int arg)
{
    if (box == 0) {
        return 0;
    }
    HUD_DrawTextureSimpleArea__FP10AglTextureP17HUD_BoundingBox16Ui(
        GetCurrentStreamTexture__14DrawObjManagerUi(_14DrawObjManager$s_singletonInstance, index),
        box, arg);
    return 1;
}
