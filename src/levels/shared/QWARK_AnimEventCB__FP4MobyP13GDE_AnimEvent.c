/* QWARK_AnimEventCB__FP4MobyP13GDE_AnimEvent -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles Qwark's footstep animation events: finds the ground he stands on and
 * plays the step.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

typedef int (*SurfaceQuery)(void *unk, VEC4 *normal, CollSurfaceInfo *info, Moby *moby);

typedef struct MobyFuncs {
    char pad_00[0x2C];
    SurfaceQuery getSurface;        /* 0x2C */
} MobyFuncs;

typedef struct MobyType {
    char pad_00[0x10];
    MobyFuncs *funcs;               /* 0x10 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
};

typedef struct GDE_AnimEvent {
    char pad_00[0x24];
    unsigned int id;                /* 0x24 */
} GDE_AnimEvent;

typedef struct FootstepSounds FootstepSounds;

#define ANIM_EVENT_FOOTSTEP 0x5F660CB5

extern FootstepSounds D_L11_003CABB0;

extern int Footstep_Update__FP4MobyPC13GDE_AnimEventPC14FootstepSoundsPC15CollSurfaceInfo(
    Moby *moby, const GDE_AnimEvent *event, const FootstepSounds *sounds, const CollSurfaceInfo *surface);

int QWARK_AnimEventCB__FP4MobyP13GDE_AnimEvent(Moby *moby, GDE_AnimEvent *event)
{
    if (event->id == ANIM_EVENT_FOOTSTEP) {
        CollSurfaceInfo info;
        VEC4 normal;
        CollSurfaceInfo *surface = 0;
        SurfaceQuery getSurface = moby->type->funcs->getSurface;

        if (getSurface != 0) {
            if (getSurface(0, &normal, &info, moby))
                surface = &info;
        }
        Footstep_Update__FP4MobyPC13GDE_AnimEventPC14FootstepSoundsPC15CollSurfaceInfo(
            moby, event, &D_L11_003CABB0, surface);
        return 1;
    }
    return 0;
}
