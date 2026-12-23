/* AglSubMeshMgr_DXtoPS3Color__FUiPUiUiUi -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts the colour channel of a vertex array in place, up to four colours
 * for each vertex.
 */

extern unsigned int AglSubMeshMgr_DXtoPS3Color__FRUi(unsigned int *color);
extern unsigned int *ApePtrAdd__H1ZUi_PX01Ui_PX01(unsigned int *base, unsigned int bytes);

void AglSubMeshMgr_DXtoPS3Color__FUiPUiUiUi(unsigned int count, unsigned int *colors, unsigned int components, unsigned int stride)
{
    while (count--) {
        colors[0] = AglSubMeshMgr_DXtoPS3Color__FRUi(&colors[0]);
        if (components > 1) {
            colors[1] = AglSubMeshMgr_DXtoPS3Color__FRUi(&colors[1]);
        }
        if (components > 2) {
            colors[2] = AglSubMeshMgr_DXtoPS3Color__FRUi(&colors[2]);
        }
        if (components > 3) {
            colors[3] = AglSubMeshMgr_DXtoPS3Color__FRUi(&colors[3]);
        }
        colors = ApePtrAdd__H1ZUi_PX01Ui_PX01(colors, stride);
    }
}
