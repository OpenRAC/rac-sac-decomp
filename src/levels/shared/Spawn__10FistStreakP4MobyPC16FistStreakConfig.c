/* Spawn__10FistStreakP4MobyPC16FistStreakConfig -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a streak on a moby and creates the ribbon of the chop whose animation
 * the moby plays, if there is one.
 * What the virtual call returns is not used.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby Moby;

typedef struct PAR_Group {
    char pad_00[0x28];
} PAR_Group;

typedef struct FistStreakConfig {
    int lifetime;                   /* 0x00 */
} FistStreakConfig;

typedef struct VirtualEntry {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*function)(void *self, Moby *moby);   /* 0x04 */
} VirtualEntry;

typedef struct FistStreak {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
    const VirtualEntry *vtable;     /* 0x08 */
    const FistStreakConfig *config; /* 0x0C */
    int time;                       /* 0x10 */
    int chop;                       /* 0x14 */
    int lifetime;                   /* 0x18 */
    Moby *moby;                     /* 0x1C */
    PAR_Group ribbon;               /* 0x20 */
    struct FistStreak *next;        /* 0x48 */
} FistStreak;

typedef struct RIBBON_Linear2DSettings RIBBON_Linear2DSettings;

typedef struct FistStreakChop {
    int anim;                       /* 0x00 */
    float startTime;                /* 0x04 */
    float startAngle;               /* 0x08 */
    float stepAngle;                /* 0x0C */
    unsigned int duration;          /* 0x10 */
    unsigned int joints;            /* 0x14 */
    VEC3 drift;                     /* 0x18 */
    float radius;                   /* 0x24 */
    const RIBBON_Linear2DSettings *settings;    /* 0x28 */
    unsigned char aroundUp;         /* 0x2C */
    char pad_2D[3];
} FistStreakChop;

typedef struct RibbonSystem {
    int handle;                     /* 0x00 */
} RibbonSystem;

extern RibbonSystem D_L01_0026CC98;
extern FistStreakChop g_FistStreak_chop[4];
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void RIBBON_CreateLinear2DFlatLocalPosRibbonGroup__FP32RIBBON_Linear2DFlatLocalPosGroupiPC23RIBBON_Linear2DSettings(
    PAR_Group *group, int system, const RIBBON_Linear2DSettings *settings);

void Spawn__10FistStreakP4MobyPC16FistStreakConfig(FistStreak *self, Moby *moby,
                                                   const FistStreakConfig *config)
{
    const VirtualEntry *attach;
    int anim;
    unsigned int i;

    self->config = config;
    self->moby = moby;
    self->lifetime = config->lifetime;
    attach = &self->vtable[3];
    attach->function((char *)self + attach->delta, moby);
    self->time = 0;
    self->chop = -1;
    anim = MOBY_GetMobyAnim__FPC4Moby(moby);
    for (i = 0; i < 4; i++) {
        if (g_FistStreak_chop[i].anim == anim) {
            self->chop = i;
            RIBBON_CreateLinear2DFlatLocalPosRibbonGroup__FP32RIBBON_Linear2DFlatLocalPosGroupiPC23RIBBON_Linear2DSettings(
                &self->ribbon, D_L01_0026CC98.handle, g_FistStreak_chop[i].settings);
            break;
        }
    }
}
