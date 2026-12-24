/* GU_GetAnalogStickDir__FP4VEC3Us -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the analog stick of a pad as a direction on the ground plane, writes
 * the unit direction and returns how far the stick is pushed, at most 1.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/02_ryllus/LEVEL_02_015258.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct ControllerData ControllerData;

extern float sqrtf(float x);
extern const ControllerData *CONTROLLER_GetData__FUi(unsigned int index);
extern unsigned int CONTROLLER_GetWorldLx__FPC14ControllerData(const ControllerData *data);
extern unsigned int CONTROLLER_GetWorldLy__FPC14ControllerData(const ControllerData *data);
extern float PLAYER_IN_NormalizeJoyVals__Fl(long value);

float GU_GetAnalogStickDir__FP4VEC3Us(VEC3 *dir, unsigned short index)
{
    const ControllerData *data;
    float magnitude;
    float x;
    float y;
    float square;
    float inverse;

    data = CONTROLLER_GetData__FUi(index);
    magnitude = 0.0f;
    x = PLAYER_IN_NormalizeJoyVals__Fl(CONTROLLER_GetWorldLx__FPC14ControllerData(data));
    y = PLAYER_IN_NormalizeJoyVals__Fl(CONTROLLER_GetWorldLy__FPC14ControllerData(data));
    if (x != 0.0f || y != 0.0f) {
        magnitude = sqrtf(x * x + y * y);
        if (magnitude > 1.0f) {
            magnitude = 1.0f;
        }
        dir->x = -x;
        dir->y = 0.0f;
        dir->z = y;
        square = dir->x * dir->x + dir->y * dir->y + dir->z * dir->z;
        if (square < 9.5367431640625e-07f) {
            return magnitude;
        }
        inverse = 1.0f / sqrtf(square);
        dir->x = dir->x * inverse;
        dir->y = dir->y * inverse;
        dir->z = dir->z * inverse;
    } else {
        dir->x = 0.0f;
        dir->y = 0.0f;
        dir->z = 0.0f;
    }
    return magnitude;
}
