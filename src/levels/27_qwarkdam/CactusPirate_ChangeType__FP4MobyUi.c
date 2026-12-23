/* CactusPirate_ChangeType__FP4MobyUi -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the pirate to another type and takes over the draw flags and update
 * distance of that type.
 */

typedef struct PirateType {
    unsigned short drawFlags;               /* 0x00 */
    char pad_02[2];
    unsigned char updateDistance;           /* 0x04 */
    char pad_05[7];
} PirateType;

typedef struct ApeObj {
    char pad_00[0x118];
    unsigned int hiddenParts;               /* 0x118 */
} ApeObj;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[1];
    unsigned char updateDistance;           /* 0x47 */
    char pad_48[4];
    ApeObj *object;                         /* 0x4C */
    char pad_50[0x24];
    unsigned short drawFlags;               /* 0x74 */
} Moby;

extern PirateType D_L27_00242658[];

void CactusPirate_ChangeType__FP4MobyUi(Moby *moby, unsigned int type)
{
    ApeObj *object = moby->object;
    PirateType *info;

    moby->mode = type;
    info = &D_L27_00242658[moby->mode];
    moby->updateDistance = info->updateDistance;
    moby->drawFlags = info->drawFlags;
    if (object != 0) {
        object->hiddenParts = ~moby->drawFlags;
    }
}
