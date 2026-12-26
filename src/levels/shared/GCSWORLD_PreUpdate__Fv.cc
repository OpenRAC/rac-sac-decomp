/* GCSWORLD_PreUpdate__Fv -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a frame of the giant Clank space world. The origin of the world, in double and in single
 * precision, is kept as that of the last frame, then the depth range of the camera, the fog and the
 * visibility mask are set.
 * C++ source: the function and its callees are declared extern "C" under their real names.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct DVEC3 { double x, y, z; } DVEC3;

typedef struct GcsWorld {
    DVEC3 origin;               /* 0x00 */
    DVEC3 lastOrigin;           /* 0x18 */
    VEC3 originF;               /* 0x30: the origin in single precision */
    VEC3 lastOriginF;           /* 0x3C */
} GcsWorld;

extern "C" GcsWorld g_gcs_world;
extern "C" float g_tweak_gcsworld_fog_farDist;
extern "C" void CAMERA_SetNearFarDepth__Fff(float nearDepth, float farDepth);
extern "C" void FOG_SetProperties__FffUif(float nearDist, float farDist, unsigned int color, float max);
extern "C" void LEVEL_SetVisMask__FUl(unsigned long mask);

extern "C" void GCSWORLD_PreUpdate__Fv(void)
{
    g_gcs_world.lastOrigin = g_gcs_world.origin;
    g_gcs_world.lastOriginF = g_gcs_world.originF;
    CAMERA_SetNearFarDepth__Fff(5.0f, 2000.0f);
    FOG_SetProperties__FffUif(50.0f, g_tweak_gcsworld_fog_farDist, 0xFF000000, 1000.0f);
    LEVEL_SetVisMask__FUl(-1);
}
