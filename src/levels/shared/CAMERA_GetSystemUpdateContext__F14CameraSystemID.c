/* CAMERA_GetSystemUpdateContext__F14CameraSystemID -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the context pointer of the camera system's current update.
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

void *CAMERA_GetSystemUpdateContext__F14CameraSystemID(int id)
{
    return D_FE_0013F650[id].updates[D_FE_0013F650[id].count].context;
}
