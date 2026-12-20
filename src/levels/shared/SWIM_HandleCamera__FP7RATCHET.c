/* SWIM_HandleCamera__FP7RATCHET -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the swim camera's distance, height and target look-up properties,
 * all blended over the same fixed interval.
 */

typedef struct RATCHET RATCHET;

extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float value, int slot, float blend, int mode);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float value, int slot, float blend, int mode);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float value, int slot, float blend, int mode);

void SWIM_HandleCamera__FP7RATCHET(RATCHET *self)
{
    CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(6.0f, 10, 1.0f, 2);
    CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(3.0f, 10, 1.0f, 2);
    CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(-0.3f, 10, 1.0f, 2);
}
