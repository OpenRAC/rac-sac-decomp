/* CLANK_AnimEventCB__FP4MobyP13GDE_AnimEvent -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles Clank's footstep animation events: plays the step and, on ground that
 * takes footprints (or when his feet are marked), records which foot came down.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby Moby;
typedef struct GDE_AnimEvent GDE_AnimEvent;

typedef struct CollSurfaceInfo {
    char pad_00[0xE];
    unsigned short type;            /* 0x0E */
    char pad_10[0x10];
} CollSurfaceInfo;

typedef int (*SurfaceQuery)(void *unk, VEC4 *normal, CollSurfaceInfo *info, Moby *moby);
typedef int (*AnimEventHandler)(Moby *moby, GDE_AnimEvent *event);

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

struct GDE_AnimEvent {
    char pad_00[0x24];
    unsigned int id;                /* 0x24 */
};

typedef struct SurfaceTypeDef {
    unsigned int id;                /* 0x00 */
    char pad_04[0xC];
} SurfaceTypeDef;

typedef struct PLAYER {
    char pad_000[0x1D8];
    float groundHeight;             /* 0x1D8 */
    char pad_1DC[0x88];
    unsigned int abilities;         /* 0x264 */
    char pad_268[0xD74];
    float stepHeight;               /* 0xFDC */
    unsigned char evenStep;         /* 0xFE0 */
    unsigned char oddStep;          /* 0xFE1 */
} PLAYER;

typedef struct FootstepSounds FootstepSounds;

#define ANIM_EVENT_FOOTSTEP 0x5F660CB5
#define SURFACE_FOOTPRINTS 0x02DAE1BE

extern AnimEventHandler D_L01_0026B514;
extern FootstepSounds D_L01_003AC868;
extern SurfaceTypeDef *G_collisionSurfaceTypeDefs;

extern int Footstep_Update__FP4MobyPC13GDE_AnimEventPC14FootstepSoundsPC15CollSurfaceInfo(
    Moby *moby, const GDE_AnimEvent *event, const FootstepSounds *sounds, const CollSurfaceInfo *surface);
extern PLAYER *MOBY_GetOwner__FPC4Moby(const Moby *moby);

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsStep(const CollSurfaceInfo *surface, int step)
{
    Bool result;

    result.value = surface != 0 && step != 0 && step != 1;
    return result;
}

static __inline__ unsigned char IsEven(int step)
{
    return !(step & 1);
}

static __inline__ Bool IsEvenStep(int step)
{
    Bool result;

    result.value = step < 6 && IsEven(step);
    return result;
}

static __inline__ Bool IsOddStep(int step)
{
    Bool result;

    result.value = step < 6 && (step & 1);
    return result;
}

int CLANK_AnimEventCB__FP4MobyP13GDE_AnimEvent(Moby *moby, GDE_AnimEvent *event)
{
    if (D_L01_0026B514 != 0) {
        int handled = D_L01_0026B514(moby, event);

        if (handled)
            return handled;
    }

    if (event->id == ANIM_EVENT_FOOTSTEP) {
        CollSurfaceInfo info;
        VEC4 normal;
        CollSurfaceInfo *surface = 0;
        SurfaceQuery getSurface = moby->type->funcs->getSurface;
        int step;

        if (getSurface != 0) {
            if (getSurface(0, &normal, &info, moby))
                surface = &info;
        }

        step = Footstep_Update__FP4MobyPC13GDE_AnimEventPC14FootstepSoundsPC15CollSurfaceInfo(
            moby, event, &D_L01_003AC868, surface);

        if (IsStep(surface, step).value) {
            PLAYER *player = MOBY_GetOwner__FPC4Moby(moby);

            if (G_collisionSurfaceTypeDefs[surface->type].id == SURFACE_FOOTPRINTS) {
                if (IsEvenStep(step).value) {
                    player->evenStep = 1;
                    player->stepHeight = player->groundHeight;
                } else if (IsOddStep(step).value) {
                    player->oddStep = 1;
                    player->stepHeight = player->groundHeight;
                }
            } else if (player->abilities & 0x100) {
                if (IsEvenStep(step).value)
                    player->evenStep = 1;
                else if (IsOddStep(step).value)
                    player->oddStep = 1;
            }
        }
        return 1;
    }
    return 0;
}
