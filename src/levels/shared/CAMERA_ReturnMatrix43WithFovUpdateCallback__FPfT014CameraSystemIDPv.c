/* CAMERA_ReturnMatrix43WithFovUpdateCallback__FPfT014CameraSystemIDPv -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the record's 4x3 matrix into its 4x4 matrix, stores the record's
 * second float to one output, and stores either the record's first float or
 * a horizontal FOV computed from the second when the first is zero. Returns
 * the 4x4 matrix pointer.
 */

typedef struct CameraMatrixRec {
    void *src43;                 /* 0x00: MATRIX43 source */
    float m4[16];                /* 0x04: MATRIX4 destination */
    float fov;                   /* 0x44 */
    float fovSrc;                /* 0x48 */
} CameraMatrixRec;

extern void VEC_CopyMat__FP7MATRIX4PC8MATRIX43(float *dst, void *src);
extern float DISPLAY_CalcFovX__Ff(float f);

float *CAMERA_ReturnMatrix43WithFovUpdateCallback__FPfT014CameraSystemIDPv(float *fovOut, float *fovSrcOut, int unused, CameraMatrixRec *r)
{
    VEC_CopyMat__FP7MATRIX4PC8MATRIX43(r->m4, r->src43);
    *fovSrcOut = r->fovSrc;
    if (r->fov == 0.0f) {
        *fovOut = DISPLAY_CalcFovX__Ff(r->fovSrc);
    } else {
        *fovOut = r->fov;
    }
    return r->m4;
}
