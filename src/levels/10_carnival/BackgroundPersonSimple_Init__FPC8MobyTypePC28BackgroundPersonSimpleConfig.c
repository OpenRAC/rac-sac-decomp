/* BackgroundPersonSimple_Init__FPC8MobyTypePC28BackgroundPersonSimpleConfig -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the simple background people: creates their group, one model with its animations for each
 * form of the type, and the white material they share.
 */

typedef struct MobyForm {
    int pad_00;
    const void *geometry;                   /* 0x04 */
    char pad_08[0x2C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    const MobyForm *forms;                  /* 0x04 */
    char pad_08[0x40];
    unsigned char numForms;                 /* 0x48 */
} MobyType;

typedef struct ApeObjVirtuals {
    char pad_00[0x18];
    short nameOffset;                       /* 0x18 */
    const char *(*getName)(const void *self);   /* 0x1C */
} ApeObjVirtuals;

typedef struct ApeObj {
    char pad_00[0xC];
    const ApeObjVirtuals *virtuals;         /* 0x0C */
    char pad_10[0x108];
    int lightMask;                          /* 0x118 */
} ApeObj;

typedef struct LWMODEL_File {
    char pad_00[0x10];
    ApeObj *object;                         /* 0x10 */
} LWMODEL_File;

typedef struct LWANIM_State {
    char pad_00[0x1C];
} LWANIM_State;

typedef struct LWANIM_StateInfo {
    char pad_00[0x10];
} LWANIM_StateInfo;

typedef struct Person {
    LWMODEL_File model;                     /* 0x00 */
    char animation[8];                      /* 0x14 */
    char accumulator[4];                    /* 0x1C */
    char table[8];                          /* 0x20 */
    LWANIM_State states[2];                 /* 0x28 */
} Person;

typedef struct PersonManager {
    char troupe[0x1C];                      /* 0x00 */
    Person *persons;                        /* 0x1C */
    int count;                              /* 0x20 */
    char pad_24[4];
    const void *config;                     /* 0x28 */
    char pad_2C[4];
    char material[0x10];                    /* 0x30 */
} PersonManager;

extern PersonManager D_L10_003B6768;
extern const char D_L10_002AC848[];
extern const char D_L10_002B05A0[];
extern const LWANIM_StateInfo D_L10_002B0580[2];
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(LWMODEL_File *file, const void *geom);
extern char *strncpy(char *out, const char *in, unsigned int size);
extern char *strncat(char *out, const char *in, unsigned int size);
extern void SetName__6ApeObjPCcb(ApeObj *self, const char *name, int flag);
extern void LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm(LWMODEL_File *model, void *file, const MobyForm *form);
extern void LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(LWANIM_State *state, const void *file, const LWANIM_StateInfo *info, int mode);
extern void LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(void *table, LWANIM_State *states, int count);
extern void LWANIM_AccumulatorCreate__FP18LWANIM_Accumulator(void *accumulator);
extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(void *material, unsigned int color, unsigned int color2, int mode);
extern void LWMODEL_MaterialReset__FP16LWMODEL_Material(void *material);

/* Takes memory from the general pool, or nothing when none is asked for. */
static __inline__ void *Allocate(unsigned int size)
{
    if (size != 0)
        return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16);
    return 0;
}

static __inline__ void AllocatePersons(PersonManager *manager, int count)
{
    manager->count = count;
    manager->persons = Allocate(count * sizeof(Person));
}

static __inline__ const char *GetName(const ApeObj *object)
{
    return object->virtuals->getName((const char *)object + object->virtuals->nameOffset);
}

static __inline__ void SetLightMask(ApeObj *object, int mask)
{
    object->lightMask = mask;
}

void BackgroundPersonSimple_Init__FPC8MobyTypePC28BackgroundPersonSimpleConfig(const MobyType *type, const void *config)
{
    int i;

    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(D_L10_003B6768.troupe, D_L10_002B05A0);
    D_L10_003B6768.config = config;
    AllocatePersons(&D_L10_003B6768, type->numForms);
    for (i = 0; i < D_L10_003B6768.count; i++) {
        const MobyForm *form = &type->forms[i];
        Person *person = &D_L10_003B6768.persons[i];
        int j;

        LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(&person->model, form->geometry);
        if (person->model.object != 0) {
            char name[0x20];

            SetLightMask(person->model.object, 1);
            strncpy(name, GetName(person->model.object), 0x20);
            strncat(name, D_L10_002AC848, 0x20);
            SetName__6ApeObjPCcb(person->model.object, name, 1);
        }
        LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm(&person->model, person->animation, form);
        for (j = 0; j < 2; j++) {
            const LWANIM_StateInfo *info = &D_L10_002B0580[j];

            LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(&person->states[j], person->animation, info, 2);
        }
        LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(person->table, person->states, 2);
        LWANIM_AccumulatorCreate__FP18LWANIM_Accumulator(person->accumulator);
    }
    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(D_L10_003B6768.material, -1, -1, 0);
    LWMODEL_MaterialReset__FP16LWMODEL_Material(D_L10_003B6768.material);
}
