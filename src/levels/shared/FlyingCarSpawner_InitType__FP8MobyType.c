/* FlyingCarSpawner_InitType__FP8MobyType -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Links the curves of all flying car spawners, allocates the shared per-point
 * tables and the troupes, and switches the spawners off when any of it fails.
 */

typedef struct Curve {
    char pad_00[0x14];
    unsigned short numPoints;       /* 0x14 */
} Curve;

typedef struct CurveLink {
    Curve *curve;                   /* 0x00 */
} CurveLink;

typedef struct FlyingCarSpawnerPvars {
    CurveLink path;                 /* 0x00 */
    char pad_04[0x30];
    int firstPoint;                 /* 0x34 */
} FlyingCarSpawnerPvars;

typedef struct Moby {
    char pad_00[0x54];
    FlyingCarSpawnerPvars *params;  /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
    char pad_40[8];
    unsigned char numForms;         /* 0x48 */
} MobyType;

typedef struct { char pad_00[0x30]; } PathPoint;
typedef struct { char pad_00[0x24]; } FlyingCar_Troupe;

typedef struct { unsigned int value; } TroupeCount;
typedef struct { MobyType *value; } TypePtr;

extern unsigned char D_L01_0026B8E8;
extern PathPoint *D_L01_0026B8EC;
extern unsigned char *D_L01_0026B8F0;
extern unsigned char *D_L01_0026B8F4;
extern FlyingCar_Troupe *D_L01_0026B8F8;
extern TroupeCount D_L01_0026B8FC;
extern TypePtr D_L01_0026B900;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void *memset(void *dst, int value, unsigned int size);
extern void FlyingCarSpawner_CreateTroupes__FP8MobyType(MobyType *type);

static __inline__ void *AllocBytes(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

void FlyingCarSpawner_InitType__FP8MobyType(MobyType *type)
{
    int numPoints;
    Moby *moby;
    Moby *end;

    D_L01_0026B900.value = type;
    end = type->mobys + type->numMobys;
    numPoints = 0;
    for (moby = type->mobys; moby != end; moby++) {
        if (moby->flags & 1) {
            FlyingCarSpawnerPvars *params = moby->params;

            if (!MOBY_InitCurveLink__FP9CurveLink(&params->path)) {
                goto disable;
            }
            if (params->path.curve->numPoints < 3) {
                goto disable;
            }
            params->firstPoint = numPoints;
            numPoints += params->path.curve->numPoints;
        }
    }

    D_L01_0026B8EC = AllocBytes(numPoints * sizeof(PathPoint));
    D_L01_0026B8F4 = AllocBytes(numPoints);
    D_L01_0026B8F0 = AllocBytes(numPoints);
    if (D_L01_0026B8EC != 0 && D_L01_0026B8F4 != 0 && D_L01_0026B8F0 != 0) {
        memset(D_L01_0026B8EC, 0, numPoints * sizeof(PathPoint));
        memset(D_L01_0026B8F4, 0, numPoints);
        memset(D_L01_0026B8F0, 0, numPoints);
        D_L01_0026B8FC.value = type->numForms;
        D_L01_0026B8F8 = AllocBytes(D_L01_0026B8FC.value * sizeof(FlyingCar_Troupe));
        if (D_L01_0026B8F8 != 0) {
            FlyingCarSpawner_CreateTroupes__FP8MobyType(type);
            return;
        }
    }
disable:
    D_L01_0026B8E8 = 1;
}
