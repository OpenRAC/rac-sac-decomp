/* func_FE_00D4D8 -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the camera globals of the module when the start-up code asks for it:
 * a vector (0, 0, 0, 1) and two world matrices that start as the identity.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { float m[4][4]; } MATRIX4;

extern const MATRIX4 g_identityMatrix;
extern VEC4 D_FE_0013F5A8;
extern MATRIX4 g_artViewerCamWorldMat;
extern MATRIX4 g_cam_worldMat;

static __inline__ void Set(VEC4 *self, float x, float y, float z, float w)
{
    self->x = x;
    self->y = y;
    self->z = z;
    self->w = w;
}

void func_FE_00D4D8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        Set(&D_FE_0013F5A8, 0.0f, 0.0f, 0.0f, 1.0f);
        g_cam_worldMat = g_identityMatrix;
        g_artViewerCamWorldMat = g_identityMatrix;
    }
}
