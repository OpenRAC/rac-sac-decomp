/* BoltController_CalcEnemySpew__FP4Moby -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how many bolts an enemy drops: its share of the level value times the
 * bolt multiplier, cut to a quarter once it has been killed often enough.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    float matrix[3][4];         /* 0x00 */
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x40 - 0x3C];
    struct MobyType *type;      /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x54 - 0x45];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    unsigned int field_5C;      /* 0x5C */
    char pad_60[0x64 - 0x60];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x80 - 0x68];
} Moby;

typedef struct BoltSpewEntry {
    int levelId;                /* 0x00 */
    char pad_04[0x0C - 0x04];
    unsigned int count;         /* 0x0C */
} BoltSpewEntry;

typedef struct MobyClassData {
    char pad_00[0x34];
    BoltSpewEntry *spew;        /* 0x34 */
    unsigned int numSpew;       /* 0x38 */
} MobyClassData;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClassData *data;        /* 0x10 */
} MobyType;

typedef struct BoltControllerState {
    float boltValue;            /* 0x00 */
} BoltControllerState;

extern Moby *D_L01_0026B328;
extern int G_levelId;
extern unsigned int MOBY_GetDeathCount__FPC4MobyPUi(const Moby *moby, unsigned int *total);
extern unsigned int MOBY_GetMobyTypeSpawnedDeathCount__FPC8MobyType(const MobyType *type);
extern float MOBY_GetBoltBaseFraction__FPC4Moby(const Moby *moby);
extern unsigned int GLOBALVARS_GetBoltMultiplier__Fv(void);

unsigned int BoltController_CalcEnemySpew__FP4Moby(Moby *self)
{
    BoltControllerState *controller = D_L01_0026B328->state;
    BoltSpewEntry *table = self->type->data->spew;

    if (table != 0) {
        BoltSpewEntry *entry = 0;
        unsigned int i;

        for (i = 0; i < self->type->data->numSpew; i++) {
            if (table[i].levelId == G_levelId) {
                entry = &table[i];
                break;
            }
        }
        if (entry != 0) {
            float value = controller->boltValue;
            int shift;

            if (self->field_5C != 0) {
                unsigned char deaths = MOBY_GetDeathCount__FPC4MobyPUi(self, 0);

                shift = deaths < 3 ? 0 : 2;
            } else {
                shift = MOBY_GetMobyTypeSpawnedDeathCount__FPC8MobyType(self->type) < entry->count * 3 ? 0 : 2;
            }
            return (unsigned int)(value * MOBY_GetBoltBaseFraction__FPC4Moby(self) * GLOBALVARS_GetBoltMultiplier__Fv()) >> shift;
        }
    }
    return 0;
}
