/* ShardGunShot_Init__FP4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the content of a shard gun shot and creates its ribbon group, with
 * the settings of the installed mod or those of the current upgrade level.
 *
 * As in the original code, the content is tested for null before its vtable is
 * set, although it is used without a test afterwards.
 */

typedef struct RIBBON_Linear2DSettings {
    char pad_00[0x28];
} RIBBON_Linear2DSettings;

typedef struct ShardGunShotContent {
    int field_00;       /* 0x00 */
    const void *vtable; /* 0x04 */
    int field_08;       /* 0x08 */
    int field_0C;       /* 0x0C */
    int field_10;       /* 0x10 */
    int field_14;       /* 0x14 */
    char ribbons[4];    /* 0x18 */
} ShardGunShotContent;

typedef struct Moby {
    char pad_00[0x58];
    ShardGunShotContent *state; /* 0x58 */
} Moby;

typedef struct GadgetData {
    char pad_00[0x5C];
    int level; /* 0x5C */
} GadgetData;

extern const char _vt$19ShardGunShotContent[];
extern int D_L03_00296418;
extern const RIBBON_Linear2DSettings D_L03_00296560;
extern const RIBBON_Linear2DSettings D_L03_00296420[];

extern unsigned int GADGET_IsModInstalled__FUiUi(unsigned int gadget, unsigned int mod);
extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void RIBBON_CreateLinear2DRibbonGroup__FP20RIBBON_Linear2DGroupiPC23RIBBON_Linear2DSettings(void *group, int system, const RIBBON_Linear2DSettings *settings);

static __inline__ ShardGunShotContent *Construct(void *mem)
{
    ShardGunShotContent *self = mem;

    if (self != 0) {
        self->vtable = _vt$19ShardGunShotContent;
    }
    return self;
}

int ShardGunShot_Init__FP4Moby(Moby *self)
{
    ShardGunShotContent *content = Construct(self->state);

    content->field_00 = 0;
    content->field_10 = 0;
    content->field_0C = 0;
    content->field_08 = 0;
    if (GADGET_IsModInstalled__FUiUi(3, 4)) {
        RIBBON_CreateLinear2DRibbonGroup__FP20RIBBON_Linear2DGroupiPC23RIBBON_Linear2DSettings(content->ribbons, D_L03_00296418, &D_L03_00296560);
    } else {
        RIBBON_CreateLinear2DRibbonGroup__FP20RIBBON_Linear2DGroupiPC23RIBBON_Linear2DSettings(
            content->ribbons, D_L03_00296418, &D_L03_00296420[GADGET_GetData__FUi(3)->level]);
    }
    return 1;
}
