/* Lvl01GuardProp_AnimEventCallback__FP4MobyP13GDE_AnimEvent -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets an animation event of the guard through only while the camera is far enough along
 * the level.
 */

typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;
typedef struct Moby Moby;
typedef struct GDE_AnimEvent GDE_AnimEvent;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

int Lvl01GuardProp_AnimEventCallback__FP4MobyP13GDE_AnimEvent(Moby *self, GDE_AnimEvent *event)
{
    return GetCameraMatrix()->row[3].z >= 19.0f;
}
