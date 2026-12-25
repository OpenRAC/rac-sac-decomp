/* VehicleObstacleMineSeeking_TypeUpdateBegin__FP8MobyType -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the render callback of the seeking mines for this frame.
 */

typedef struct MobyType MobyType;

extern void DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(int layer, void (*callback)(int layer, void *arg), void *arg);
extern void VehicleObstacleMineSeeking_Render__F10DRAW_LayerPv(int layer, void *arg);

void VehicleObstacleMineSeeking_TypeUpdateBegin__FP8MobyType(MobyType *type)
{
    DRAW_AddStageRenderCallback__F10DRAW_LayerPF10DRAW_LayerPv_vPv(2, VehicleObstacleMineSeeking_Render__F10DRAW_LayerPv, type);
}
