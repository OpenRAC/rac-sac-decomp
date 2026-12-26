/* BackgroundPerson_Init__FPC8MobyTypePC22BackgroundPersonConfigPC27BackgroundPersonDamageParamUi -- 1220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the troupe of people in the background: one model for each form of the moby type, with
 * its animations, its states and its damage entry. On level 18 the first form is made larger and
 * is drawn from farther away. A fixed ending is added to the name of every model.
 * For the larger form the retail code stores the old scale, the raised scale and the temporary of
 * the sum on the stack and reads none of them.
 * Two checks are ours, and nothing reads their results: whether the name and the text added to
 * it are both empty, and whether the model or its geometry is missing. No instruction is left of
 * them, but without them the numbers used in the loop over the models are kept elsewhere.
 */

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16))) AVec3;

typedef unsigned int vfreg __attribute__((mode(TI)));

typedef struct VfMem {
    vfreg v;
} VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

/* The bits of a float in the x component of a vector register, by way of a general register.
   Two statements: the scheduler moves other instructions between them. */
static __inline__ vfreg EeVuFromFloat(float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    return r;
}

/* The x component of b added to, or taken from, every component of a. */
static __inline__ vfreg EeVuAddX(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vaddx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* The vector operators build their result in a temporary and assign it. */
static __inline__ void Assign(AVec3 *out, const AVec3 *v)
{
    EeVuStore(out, EeVuLoad(v));
}

typedef struct ApeObj ApeObj;

typedef struct ModelData {
    char pad_00[0x110];
    unsigned long flags;           /* 0x110 */
} ModelData;

typedef struct Lod {
    float distance;                     /* 0x00 */
    int unk_04;                         /* 0x04 */
} Lod;

typedef struct LodSet {
    char pad_00[0x70];
    unsigned char count;                /* 0x70 */
    char pad_71[0xB];
    ModelData *data;                    /* 0x7C */
    Lod lods[1];                        /* 0x80 */
} LodSet;

typedef struct ApeObjVtbl {
    char pad_00[0x18];
    short getNameDelta;                 /* 0x18 */
    short getNameIndex;
    const char *(*getName)(void *self); /* 0x1C */
} ApeObjVtbl;

struct ApeObj {
    char pad_00[0xC];
    const ApeObjVtbl *vtbl;             /* 0x0C */
    char pad_10[0x80];
    AVec3 scale;                        /* 0x90 */
    unsigned long unk_A0_0 : 34;   /* 0xA0 */
    unsigned long scaled : 1;
    unsigned long unk_A0_35 : 29;
    char pad_A8[0x24];
    LodSet *lodSet;                     /* 0xCC */
    char pad_D0[0x48];
    int unk_118;                        /* 0x118 */
    char pad_11C[0x10];
    float drawDistanceSquared;          /* 0x12C */
    unsigned long unk_130_0 : 49;  /* 0x130 */
    unsigned long unk_130_49 : 1;
    unsigned long unk_130_50 : 14;
};

typedef struct MobyCollPrims MobyCollPrims;

typedef struct MobyForm {
    char pad_00[4];
    const void *geometry;               /* 0x04 */
    char pad_08[4];
    MobyCollPrims *prims;               /* 0x0C */
    MobyCollPrims *extraPrims;          /* 0x10 */
    char pad_14[0xC];
    int damageId;                       /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                    /* 0x04 */
    char pad_08[0x40];
    unsigned char formCount;            /* 0x48 */
} MobyType;

typedef struct AnimData {
    char pad_00[4];
    unsigned short count;               /* 0x04 */
} AnimData;

typedef struct LWMODEL_File {
    char pad_00[0x10];
    ApeObj *instance;                   /* 0x10 */
} LWMODEL_File;

typedef struct LWANIM_File {
    int unk_00;                         /* 0x00 */
    AnimData *data;                     /* 0x04 */
} LWANIM_File;

typedef struct LWANIM_Accumulator {
    int unk_00;                         /* 0x00 */
} LWANIM_Accumulator;

typedef struct LWANIM_Table {
    char pad_00[8];
} LWANIM_Table;

typedef struct LWANIM_State {
    char pad_00[0x1C];
} LWANIM_State;

typedef struct LWANIM_StateInfo {
    char pad_00[0x10];
} LWANIM_StateInfo;

typedef struct BackgroundPersonConfig BackgroundPersonConfig;

typedef struct BackgroundPersonDamageParam {
    int id;                             /* 0x00 */
    char pad_04[0x18];
} BackgroundPersonDamageParam;

typedef struct BackgroundPersonModel {
    LWMODEL_File model;                 /* 0x00 */
    LWANIM_File anim;                   /* 0x14 */
    LWANIM_Accumulator accumulator;     /* 0x1C */
    LWANIM_Table table;                 /* 0x20 */
    LWANIM_State states[6];             /* 0x28 */
    const BackgroundPersonDamageParam *damage;  /* 0xD0 */
} BackgroundPersonModel;

typedef struct BackgroundPersonTroupe {
    char pad_00[0x1C];
    BackgroundPersonModel *models;      /* 0x1C */
    int numModels;                      /* 0x20 */
    int unk_24;
    const BackgroundPersonConfig *config;   /* 0x28 */
    int unk_2C;
    char material[4];                   /* 0x30 */
} BackgroundPersonTroupe;

extern int G_levelId;
extern const AVec3 _10AVec3Const$ONE;
extern BackgroundPersonTroupe D_L10_003B6730;
extern MobyType D_L10_0026EC30;
extern const char D_L10_002AC848[];
extern const char D_L10_002B04D0[];
extern const LWANIM_StateInfo D_L10_002B0470[];
extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void Dirty__6ApeObj(ApeObj *object);
extern void SetName__6ApeObjPCcb(ApeObj *object, const char *name, int copy);
extern char *strncpy(char *to, const char *from, unsigned int size);
extern char *strncat(char *to, const char *from, unsigned int size);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(LWMODEL_File *file, const void *geometry);
extern void LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm(LWMODEL_File *model, LWANIM_File *file, const MobyForm *form);
extern void LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(LWANIM_State *state, const LWANIM_File *file, const LWANIM_StateInfo *info, int count);
extern void LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(LWANIM_Table *table, LWANIM_State *states, int count);
extern void LWANIM_AccumulatorCreate__FP18LWANIM_Accumulator(LWANIM_Accumulator *accumulator);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const LWMODEL_File *file, int index);
extern void BackgroundPerson_ScalePrims__FP13MobyCollPrimsf(MobyCollPrims *prims, float scale);
extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(void *material, unsigned int a, unsigned int b, int c);
extern void LWMODEL_MaterialReset__FP16LWMODEL_Material(void *material);

static __inline__ void *Allocate(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

static __inline__ const char *GetName(ApeObj *object)
{
    return object->vtbl->getName((char *)object + object->vtbl->getNameDelta);
}

static __inline__ unsigned short GetCount(const AnimData *data)
{
    return data->count;
}

static __inline__ int GetAnimCount(const AnimData *data)
{
    return data != 0 ? GetCount(data) : 0;
}

/* A byte-sized truth value, like the C++ bool. */
typedef struct Bool8 {
    unsigned char value;
} Bool8;

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(__builtin_fabsf(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ unsigned char IsEqual(const AVec3 *a, const AVec3 *b, float epsilon)
{
    Bool8 equal;

    equal.value = 0;
    if (IsNear(a->x, b->x, epsilon) && IsNear(a->y, b->y, epsilon) && IsNear(a->z, b->z, epsilon))
        equal.value = 1;
    return equal.value;
}

/* Notes whether the scale is anything but one. */
static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    Assign(&object->scale, scale);
    object->scaled = !IsEqual(&object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

/* The same amount added to every component. */
static __inline__ void Raise(AVec3 *out, const AVec3 *a, float amount)
{
    AVec3 t;

    EeVuStore(&t, EeVuAddX(EeVuLoad(a), EeVuFromFloat(amount)));
    Assign(out, &t);
}

static __inline__ unsigned char HasShadowLod(const ModelData *data)
{
    return data->flags >> 16;
}

static __inline__ Lod *GetLod(LodSet *set, int level)
{
    return &set->lods[level];
}

static __inline__ int GetLastLod(const LodSet *set)
{
    int last = set->count - 1;

    if (HasShadowLod(set->data) & 1)
        last = set->count - 2;
    return last;
}

static __inline__ void SetLodDistance(LodSet *set, int level, float distance)
{
    GetLod(set, level)->distance = distance;
}

static __inline__ void SetDrawDistanceSquared(LWMODEL_File *model, float squared)
{
    model->instance->unk_130_49 = 0;
    model->instance->drawDistanceSquared = squared;
}

/* Enlarges a model and draws it from farther away. */
static __inline__ void Enlarge(LWMODEL_File *model)
{
    AVec3 scale;

    Assign(&scale, &model->instance->scale);
    Raise(&scale, &scale, 1.8f);
    SetScale(model->instance, &scale);
    if (model->instance->lodSet != 0)
        SetLodDistance(model->instance->lodSet, GetLastLod(model->instance->lodSet), 200.0f);
    SetDrawDistanceSquared(model, 40000.0f);
}

/* Adds a text behind another one. */
static __inline__ void StrAppend(char *to, const char *from, unsigned int size)
{
    int ignored;

    ignored = to[0] == 0 && from[0] == 0;
    strncat(to, from, size);
}

/* Marks the name of a model as one of the background. */
static __inline__ void Rename(LWMODEL_File *model)
{
    char name[32];

    strncpy(name, GetName(model->instance), sizeof(name));
    StrAppend(name, D_L10_002AC848, sizeof(name));
    SetName__6ApeObjPCcb(model->instance, name, 1);
}

void BackgroundPerson_Init__FPC8MobyTypePC22BackgroundPersonConfigPC27BackgroundPersonDamageParamUi(
    const MobyType *type, const BackgroundPersonConfig *config, const BackgroundPersonDamageParam *damages,
    unsigned int damageCount)
{
    BackgroundPersonTroupe *troupe = &D_L10_003B6730;
    int i;

    D_L10_0026EC30.forms = type->forms;
    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(troupe, D_L10_002B04D0);
    troupe->config = config;
    troupe->numModels = type->formCount;
    troupe->models = Allocate(troupe->numModels * sizeof(BackgroundPersonModel));
    for (i = 0; i < D_L10_003B6730.numModels; i++) {
        BackgroundPersonModel *model = &D_L10_003B6730.models[i];
        const MobyForm *form = &type->forms[i];
        int count;
        int ignored;
        int k;
        unsigned int j;
        float scale;

        LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(&model->model, form->geometry);
        if (model->model.instance != 0) {
            if (G_levelId == 18 && i == 0)
                Enlarge(&model->model);
            model->model.instance->unk_118 = 1;
            Rename(&model->model);
        }
        ignored = model->model.instance == 0 || form->geometry == 0;
        LWANIM_FileCreate__FP12LWMODEL_FileP11LWANIM_FilePC8MobyForm(&model->model, &model->anim, form);
        count = GetAnimCount(model->anim.data);
        for (k = 0; k < count; k++) {
            const LWANIM_StateInfo *info = &D_L10_002B0470[k];

            LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(&model->states[k], &model->anim, info, count);
        }
        for (j = 0; j < damageCount; j++) {
            if (form->damageId == damages[j].id) {
                model->damage = &damages[j];
                break;
            }
        }
        LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(&model->table, model->states, count);
        LWANIM_AccumulatorCreate__FP18LWANIM_Accumulator(&model->accumulator);
        scale = 1.0f / LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(&model->model, 0);
        if (form->prims != 0)
            BackgroundPerson_ScalePrims__FP13MobyCollPrimsf(form->prims, scale);
        if (form->extraPrims != 0)
            BackgroundPerson_ScalePrims__FP13MobyCollPrimsf(form->extraPrims, scale);
    }
    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(D_L10_003B6730.material, 0xFFFFFFFF, 0xFFFFFFFF, 0);
    LWMODEL_MaterialReset__FP16LWMODEL_Material(D_L10_003B6730.material);
}
