/* Lvl07GearEventCtrl_ForceEnd__FP4Moby -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts everything the gear event controls into its final state: the midges die,
 * the gears rise and the light turns green, all without any transition.
 */

typedef struct Moby Moby;

typedef struct GearEventParams {
    Moby *midge;                /* 0x00 */
    Moby *midges[2];            /* 0x04 */
    void *trigger_0C;           /* 0x0C */
    Moby *moby_10;              /* 0x10 */
    Moby *moby_14;              /* 0x14 */
    Moby *light;                /* 0x18 */
    Moby *moby_1C;              /* 0x1C */
    Moby *gears[3];             /* 0x20 */
    Moby *moby_2C;              /* 0x2C */
    void *trigger_30;           /* 0x30 */
    void *trigger_34;           /* 0x34 */
    void *trigger_38;           /* 0x38 */
    void *trigger_3C;           /* 0x3C */
    Moby *mobys_40[3];          /* 0x40 */
    Moby *mobys_4C[3];          /* 0x4C */
} GearEventParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    GearEventParams *params;    /* 0x54 */
    char pad_58[0x64 - 0x58];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x6C - 0x68];
    unsigned int color;         /* 0x6C */
};

extern void Lvl07GearEventMidge_DieMidgeDie__FP4MobybT1(Moby *moby, int second, int skip);
extern void Lvl07Gear_Rise__FP4Mobyb(Moby *moby, int immediate);

void Lvl07GearEventCtrl_ForceEnd__FP4Moby(Moby *self)
{
    GearEventParams *params = self->params;
    Moby *light;

    {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            params->mobys_40[i]->mode = 2;
            params->mobys_4C[i]->flags |= 0x10;
        }
    }
    light = params->light;
    light->mode = 1;
    light->color = 0xFF00FF00;
    Lvl07GearEventMidge_DieMidgeDie__FP4MobybT1(params->midge, 1, 1);
    {
        unsigned int i;

        for (i = 0; i < 2; i++) {
            Lvl07GearEventMidge_DieMidgeDie__FP4MobybT1(params->midges[i], 0, 1);
        }
    }
    {
        unsigned int i;

        for (i = 0; i < 3; i++) {
            Lvl07Gear_Rise__FP4Mobyb(params->gears[i], 1);
        }
    }
}
