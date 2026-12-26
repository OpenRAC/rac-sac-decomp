/* ClankHoverCar_Init__FP4Moby -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up Clank's hover car: the hover vehicle, its animation callback, its counters
 * and the sounds of the race. The effect list is cleared twice, by the
 * construction and by the setup, as in the original. The result of
 * the hover vehicle's setup is not used.
 */

struct Moby;

typedef struct AnimSet {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);    /* 0xB0 */
} AnimSet;

typedef struct HoverCar {
    char pad_00[0xD0];
    const void *constraints;                /* 0xD0 */
    char pad_D4[0x1C];
    const void *vtable;                     /* 0xF0 */
    char pad_F4[0xE8];
    int timer;                              /* 0x1DC */
    int unk_1E0;                            /* 0x1E0 */
    unsigned char unk_1E4;                  /* 0x1E4 */
    int unk_1E8;                            /* 0x1E8 */
    int unk_1EC[2];                         /* 0x1EC */
    int unk_1F4;                            /* 0x1F4 */
    float spinTime;                         /* 0x1F8 */
    unsigned char unk_1FC;                  /* 0x1FC */
    float unk_200;                          /* 0x200 */
    void *effects;                          /* 0x204 */
} HoverCar;

typedef struct Moby {
    char pad_00[0x48];
    AnimSet *animSet;                       /* 0x48 */
    char pad_4C[0xC];
    HoverCar *state;                        /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;               /* 0x74 */
} Moby;

extern const char _vt$20ClankHoverCarContent[];
extern const char D_L26_00203610[];
extern const char D_L26_003367B0[];
extern void ClankVehicleHover_Init__FP4MobyPC23ClankVehicleHoverConfig(Moby *moby, const void *config);
extern void ClankHoverCar_PostAnimCallback__FP4Moby(Moby *moby);
extern void Level09RaceSound_Init__Fv(void);

static __inline__ void Construct(HoverCar *car)
{
    if (car != 0) {
        car->vtable = _vt$20ClankHoverCarContent;
        car->effects = 0;
    }
}

int ClankHoverCar_Init__FP4Moby(Moby *moby)
{
    HoverCar *car = moby->state;
    int i;

    Construct(car);
    ClankVehicleHover_Init__FP4MobyPC23ClankVehicleHoverConfig(moby, D_L26_00203610);
    moby->drawFlags = 0xA1;
    moby->animSet->postAnim = ClankHoverCar_PostAnimCallback__FP4Moby;
    car->constraints = D_L26_003367B0;
    car->timer = 0;
    car->unk_1E0 = 0;
    car->unk_1E4 = 0;
    car->unk_1E8 = 0;
    car->unk_1F4 = 0;
    for (i = 0; i < 2; i++)
        car->unk_1EC[i] = 0;
    car->effects = 0;
    car->unk_1FC = 0;
    car->spinTime = 0.0f;
    car->unk_200 = 0.5f;
    Level09RaceSound_Init__Fv();
    return 1;
}
