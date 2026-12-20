/* ClankVehicle_UpdatePredictor__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the vehicle's predictor from the object's position and copies
 * that position into the vehicle's predictor-position record.
 */

extern void Predictor_Update__FP9PredictorPC4VEC3PC20PredictorConstraints(void *predictor,
                                                                        const void *position,
                                                                        const void *constraints);

void ClankVehicle_UpdatePredictor__FP4Moby(char *self)
{
    char *v;
    float *pos;
    float *dst;

    v = *(char **)(self + 0x58);
    pos = (float *)(self + 0x30);
    Predictor_Update__FP9PredictorPC4VEC3PC20PredictorConstraints(v + 0x88, pos,
                                                                  *(void **)(v + 0xD0));
    dst = (float *)(v + 0xC4);
    dst[0] = pos[0];
    dst[1] = pos[1];
    dst[2] = pos[2];
}
