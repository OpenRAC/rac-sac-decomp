/* VehicleObstacleMine_TypeUpdateBegin__FP8MobyType -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the drawing of all the mines of this type for the frame.
 */

typedef struct MobyType MobyType;

extern void VehicleObstacleMine_Render__F10DRAW_LayerPv(int layer, void *arg);
extern void DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(
    int layer, void (*callback)(int, void *), void *arg);

void VehicleObstacleMine_TypeUpdateBegin__FP8MobyType(MobyType *type)
{
    DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(
        2, VehicleObstacleMine_Render__F10DRAW_LayerPv, type);
}
