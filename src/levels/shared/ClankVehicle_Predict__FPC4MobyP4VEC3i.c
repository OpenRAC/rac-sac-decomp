/* ClankVehicle_Predict__FPC4MobyP4VEC3i -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Predicts where the vehicle is after a number of frames. It keeps its height and
 * advances along z at least at the speed of a diagonal course.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Predictor {
    int data[15];
} Predictor;

typedef struct PredictorConstraints {
    float speed;                    /* 0x00 */
} PredictorConstraints;

typedef struct VehicleVars {
    char pad_00[0x88];
    Predictor predictor;            /* 0x88 */
    char pad_C4[0xC];
    const PredictorConstraints *constraints; /* 0xD0 */
} VehicleVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    VehicleVars *vars;              /* 0x58 */
} Moby;

extern void Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(
    const Predictor *predictor, VEC2 *out, unsigned int frames, const PredictorConstraints *constraints);

void ClankVehicle_Predict__FPC4MobyP4VEC3i(const Moby *self, VEC3 *out, int frames)
{
    VehicleVars *vars = self->vars;
    VEC2 place;
    float least;

    Predictor_Predict__FPC9PredictorP4VEC2UiPC20PredictorConstraints(&vars->predictor, &place, frames, vars->constraints);
    out->x = place.x;
    out->z = place.y;
    out->y = self->pos.y;
    least = frames * vars->constraints->speed * 0.70710677f + self->pos.z;
    if (out->z < least)
        out->z = least;
}
