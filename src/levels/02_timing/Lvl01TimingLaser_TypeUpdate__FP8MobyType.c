/* Lvl01TimingLaser_TypeUpdate__FP8MobyType -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records whether the camera is on the negative side of the level's Z origin,
 * once the camera has been updated.
 */

struct MobyType;

typedef struct CameraMatrix {
    float m[4][4];
} CameraMatrix;

extern unsigned char g_cam_HasBeenUpdated;
extern CameraMatrix g_cam_worldMat;
extern unsigned char D_L02_0021212E;

static __inline__ CameraMatrix *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

void Lvl01TimingLaser_TypeUpdate__FP8MobyType(struct MobyType *type)
{
    CameraMatrix *camera = GetCameraMatrix();

    if (camera != 0) {
        D_L02_0021212E = camera->m[3][2] < 0.0f;
    }
}
