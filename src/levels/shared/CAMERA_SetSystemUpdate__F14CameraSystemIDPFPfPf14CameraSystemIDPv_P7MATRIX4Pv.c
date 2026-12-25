/* CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the given callback and context the only update of a camera system.
 */

struct MATRIX4;

typedef struct MATRIX4 *(*CameraUpdateFunc)(float *pos, float *target, int id, void *context);

typedef struct CameraUpdate {
    CameraUpdateFunc func;
    void *context;
} CameraUpdate;

typedef struct CameraSystem {
    CameraUpdate updates[4];
    int count;               /* 0x20 */
    struct MATRIX4 *matrix;  /* 0x24 */
    int pad_28[2];
} CameraSystem;

extern CameraSystem D_FE_0013F650[];

void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
    int id, CameraUpdateFunc func, void *context)
{
    D_FE_0013F650[id].count = 0;
    D_FE_0013F650[id].updates[0].func = func;
    D_FE_0013F650[id].updates[0].context = context;
}
