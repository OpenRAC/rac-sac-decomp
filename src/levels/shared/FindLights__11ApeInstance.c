/* FindLights__11ApeInstance -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Refreshes the lights of an instance once a frame: looks for its global and
 * local lights again when they are due, otherwise only processes the known ones.
 */

typedef struct AglLightMgr {
    union {
        unsigned long long flags;           /* 0x00 */
        struct {
            unsigned char bits;             /* 0x00 */
            unsigned char updateDelay;      /* 0x01 */
            unsigned char lightCount;       /* 0x02 */
            unsigned char globalCount;      /* 0x03 */
            unsigned int frame;             /* 0x04 */
        } b;
    } u;
    struct ApeInstance *ambient;            /* 0x08 */
    struct ApeInstance *lights[4];          /* 0x0C */
} AglLightMgr;

typedef struct ApeInstance {
    char pad_000[0x110];
    AglLightMgr *lightMgr;                  /* 0x110 */
    unsigned int lightMask;                 /* 0x114 */
} ApeInstance;

typedef struct ApeTime {
    unsigned int frame;                     /* 0x00 */
} ApeTime;

typedef struct AglGlobals {
    char pad_00[0x44];
    unsigned int globalLightFrame;          /* 0x44 */
    unsigned int localLightFrame;           /* 0x48 */
    char pad_4C[0x6C];
    unsigned char lightUpdatePeriod;        /* 0xB8 */
} AglGlobals;

extern AglGlobals gaglGlobals;

extern AglLightMgr *Create__11AglLightMgr(void);
extern ApeTime *Inst__3Ape(void);
extern void ProcessLights__11ApeInstance(ApeInstance *self);
extern void FindGlobalLights__11ApeInstance(ApeInstance *self);
extern void FindLocalLights__11ApeInstance(ApeInstance *self);

static __inline__ unsigned long long GetFlag(const AglLightMgr *mgr, unsigned long long flag)
{
    return mgr->u.flags & flag;
}

/* True when the lights were already refreshed this frame. */
static __inline__ int IsCurrent(const AglLightMgr *mgr)
{
    unsigned int now = Inst__3Ape()->frame;

    return mgr->u.b.frame == now;
}

/* Counts the delay down by the elapsed frames; true when the lights are due. */
static __inline__ unsigned char IsUpdateDue(AglLightMgr *mgr, unsigned char elapsed, unsigned char period)
{
    int left;

    if (period == 0) {
        return 1;
    }
    elapsed = elapsed < period ? elapsed : period;
    left = mgr->u.b.updateDelay - elapsed;
    if (left >= 0) {
        mgr->u.b.updateDelay = left;
        return 0;
    }
    mgr->u.b.updateDelay = period + left;
    return 1;
}

void FindLights__11ApeInstance(ApeInstance *self)
{
    if (self->lightMask == 0) {
        return;
    }
    if (self->lightMgr == 0) {
        self->lightMgr = Create__11AglLightMgr();
    } else {
        if (IsCurrent(self->lightMgr)) {
            return;
        }
        if (GetFlag(self->lightMgr, 1)) {
            if (self->lightMgr->u.b.frame < gaglGlobals.globalLightFrame) {
                self->lightMgr->u.flags &= ~1LL;
            } else if (self->lightMgr->u.b.frame >= gaglGlobals.localLightFrame) {
                unsigned int elapsed = Inst__3Ape()->frame - self->lightMgr->u.b.frame;

                if (!IsUpdateDue(self->lightMgr, elapsed, gaglGlobals.lightUpdatePeriod)) {
                    ProcessLights__11ApeInstance(self);
                    return;
                }
            }
        }
    }
    self->lightMgr->u.b.frame = Inst__3Ape()->frame;
    FindGlobalLights__11ApeInstance(self);
    FindLocalLights__11ApeInstance(self);
    ProcessLights__11ApeInstance(self);
}
