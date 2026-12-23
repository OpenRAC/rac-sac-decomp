/* HighStakesGB_StartEntryCam__FP7MATRIX4f -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the entry camera of a high-stakes game: the camera takes the given matrix
 * for the given time, and its position is recorded as the camera position.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

extern float D_L15_00259864;
extern VEC3 D_L15_0039BB78;
extern int CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(float *a, float *b, int id, void *arg);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);

static __inline__ void CopyPosition(VEC3 *to, const VEC4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

void HighStakesGB_StartEntryCam__FP7MATRIX4f(MATRIX4 *matrix, float time)
{
    D_L15_00259864 = time;
    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
        0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, matrix);
    CopyPosition(&D_L15_0039BB78, &matrix->row[3]);
}
