/* TreeHouse_lightningDisk_Init__FP4Moby -- 896 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the disk's callback list empty, sets both of its distances and copies
 * the default spark settings to the four sparks that all disks share.
 * The list head is cleared twice, once when the list is constructed and once here,
 * as in the retail code.
 */

typedef struct {
    int first;                      /* 0x00 */
    int unk_04;                     /* 0x04 */
} EffectList;

typedef struct {
    float values[30];
} SparkConfig;

typedef struct {
    char pad_00[0x58];
    EffectList *effects;            /* 0x58 */
    char pad_5C[0x1A];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

extern SparkConfig D_L31_00249660;
extern SparkConfig D_L31_0038A190;
extern SparkConfig D_L31_0038A208;
extern SparkConfig D_L31_0038A280;
extern SparkConfig D_L31_0038A2F8;

static __inline__ EffectList *ConstructList(EffectList *list)
{
    if (list != 0)
        list->first = 0;
    return list;
}

int TreeHouse_lightningDisk_Init__FP4Moby(Moby *moby)
{
    EffectList *effects = ConstructList(moby->effects);

    moby->updateDistance = 10;
    moby->drawDistance = 10;
    D_L31_0038A190 = D_L31_00249660;
    D_L31_0038A208 = D_L31_00249660;
    D_L31_0038A280 = D_L31_00249660;
    D_L31_0038A2F8 = D_L31_00249660;
    effects->unk_04 = 0;
    effects->first = 0;
    return 1;
}
