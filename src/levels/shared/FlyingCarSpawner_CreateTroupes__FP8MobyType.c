/* FlyingCarSpawner_CreateTroupes__FP8MobyType -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates one troupe of flying cars for each form of the spawner type and
 * attaches the effects that belong to the form.
 */

typedef struct MobyForm {
    int unk_00;
    const struct ApeGeomDef *geom;  /* 0x04 */
    char pad_08[0x18];
    unsigned int sig;               /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms;         /* 0x48 */
} MobyType;

struct ACTOR_Troupe;

typedef void (*FlyingCarEffectFn)(struct ACTOR_Troupe *troupe);

typedef struct FlyingCar_Troupe {
    char pad_00[0x1C];
    const struct ApeGeomDef *geom_def;  /* 0x1C */
    FlyingCarEffectFn effects;      /* 0x20 */
} FlyingCar_Troupe;

typedef struct { unsigned int value; } TroupeCount;

extern FlyingCar_Troupe *D_L01_0026B8F8;
extern TroupeCount D_L01_0026B8FC;

extern void *memset(void *dst, int value, unsigned int size);
extern void FlyingCar_CreateTroupe__FP16FlyingCar_TroupePC10ApeGeomDef(FlyingCar_Troupe *troupe, const struct ApeGeomDef *geom);
extern FlyingCarEffectFn FlyingCarEffects_Register__FUi(unsigned int sig);

void FlyingCarSpawner_CreateTroupes__FP8MobyType(MobyType *type)
{
    unsigned int i;

    D_L01_0026B8FC.value = type->numForms;
    memset(D_L01_0026B8F8, 0, D_L01_0026B8FC.value * sizeof(FlyingCar_Troupe));
    for (i = 0; i < D_L01_0026B8FC.value; i++) {
        FlyingCar_Troupe *troupe = &D_L01_0026B8F8[i];

        FlyingCar_CreateTroupe__FP16FlyingCar_TroupePC10ApeGeomDef(troupe, type->forms[i].geom);
        troupe->effects = FlyingCarEffects_Register__FUi(type->forms[i].sig);
    }
}
