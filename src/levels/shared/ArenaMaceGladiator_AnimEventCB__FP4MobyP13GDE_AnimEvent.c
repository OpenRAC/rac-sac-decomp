/* ArenaMaceGladiator_AnimEventCB__FP4MobyP13GDE_AnimEvent -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles an animation event of the creature: a footstep event looks for the
 * ground below and plays the footstep sounds of the creature's form, then every
 * event goes on to the common arena handler.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x8];
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct GDE_AnimEvent {
    char pad_00[0x24];
    int type;                       /* 0x24 */
} GDE_AnimEvent;

typedef struct CollSurfaceInfo {
    VEC3 normal;                    /* 0x00 */
    char pad_0C[0x4];
    Moby *moby;                     /* 0x10 */
    int type;                       /* 0x14 */
    char pad_18[0x8];
} CollSurfaceInfo;

typedef struct FootstepSounds {
    char data[0x240];
} FootstepSounds;

extern const FootstepSounds D_L03_003D6628[];
extern float D_L03_00302A44;

extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *height, CollSurfaceInfo *surface, const VEC3 *from, float bottom, int mask, int flags);
extern void Footstep_Update__FP4MobyPC13GDE_AnimEventPC14FootstepSoundsPC15CollSurfaceInfo(Moby *self, const GDE_AnimEvent *event, const FootstepSounds *sounds, const CollSurfaceInfo *surface);
extern int Arena_AnimEventCB__FP4MobyP13GDE_AnimEvent(Moby *self, GDE_AnimEvent *event);

int ArenaMaceGladiator_AnimEventCB__FP4MobyP13GDE_AnimEvent(Moby *self, GDE_AnimEvent *event)
{
    if (event->type == 0x5F660CB5) {
        CollSurfaceInfo surface;
        float height;
        const VEC3 *pos = &self->pos;
        unsigned char hit = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&height, &surface, pos, pos->y - D_L03_00302A44, 0x78, 0);

        Footstep_Update__FP4MobyPC13GDE_AnimEventPC14FootstepSoundsPC15CollSurfaceInfo(self, event, &D_L03_003D6628[self->form], hit ? &surface : 0);
    }
    return Arena_AnimEventCB__FP4MobyP13GDE_AnimEvent(self, event);
}
