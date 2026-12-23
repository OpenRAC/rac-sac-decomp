/* SensorDog_AnimEventCB__FP4MobyP13GDE_AnimEvent -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles a footstep event of the sensor dog's animation: finds the ground under the dog
 * and plays the footstep for its surface. Other events are left unhandled.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

typedef struct GDE_AnimEvent {
    char pad_00[0x24];
    unsigned int id;                /* 0x24 */
} GDE_AnimEvent;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[4];
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
} CollSurfaceInfo;

typedef struct FootstepSounds FootstepSounds;

extern float D_L01_002D7CC4;
extern const FootstepSounds D_L01_003B0AB0;

extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *outHeight, CollSurfaceInfo *outInfo, const VEC3 *origin, float bottom, int flags,
    int arg6);
extern int Footstep_Update__FP4MobyPC13GDE_AnimEventPC14FootstepSoundsPC15CollSurfaceInfo(
    Moby *moby, const GDE_AnimEvent *event, const FootstepSounds *sounds,
    const CollSurfaceInfo *surface);

/* Looks for the ground under a point, down to the usual depth. */
static __inline__ int FindGround(float *outHeight, CollSurfaceInfo *outInfo, const VEC3 *pos)
{
    return MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
        outHeight, outInfo, pos, pos->y - D_L01_002D7CC4, 0x78, 0);
}

int SensorDog_AnimEventCB__FP4MobyP13GDE_AnimEvent(Moby *self, GDE_AnimEvent *event)
{
    CollSurfaceInfo info;
    float height;
    unsigned char touched;

    if (event->id != 0x5F660CB5)
        return 0;
    touched = FindGround(&height, &info, &self->pos);
    Footstep_Update__FP4MobyPC13GDE_AnimEventPC14FootstepSoundsPC15CollSurfaceInfo(
        self, event, &D_L01_003B0AB0, touched ? &info : 0);
    return 1;
}
