/* VehicleObstacle_TypeInit__FP8MobyType -- 684 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts the obstacle mobys into one list per vehicle section and gives each
 * obstacle form that has a model its shrapnel group.
 */

#define NUM_SECTIONS 31

typedef struct Moby {
    char pad_00[0x7B];
    unsigned char section;          /* 0x7B */
    char pad_7C[4];
} Moby;

typedef struct FormModel {
    char pad_00[4];
    int numParts;                   /* 0x04 */
} FormModel;

typedef struct MobyForm {
    char pad_00[0x18];
    FormModel *model;               /* 0x18 */
    char pad_1C[0x18];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[4];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
    char pad_40[8];
    unsigned char numForms;         /* 0x48 */
} MobyType;

typedef struct ShrapnelGroup {
    char pad_00[0x24];
    void *field_24;                 /* 0x24 */
    char pad_28[0xC];
} ShrapnelGroup;

typedef struct ObstacleList {
    Moby **mobys;                   /* 0x00 */
    int count;                      /* 0x04 */
} ObstacleList;

extern struct { int id; } G_levelId;
extern float D_L08_00322508;
extern struct { MobyType *type; } D_L08_001F06EC;
extern struct { ShrapnelGroup **groups; } D_L08_001F06E8;
extern ObstacleList D_L08_00322510[NUM_SECTIONS];
extern char D_L08_00225098[];
extern char D_L08_001F0770[];
extern char D_L08_001F06F0[];
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(void *group, const void *form, const void *config);
extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(void *config);

static __inline__ void *AllocList(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10) : 0;
}

static __inline__ void AllocGroups(ShrapnelGroup ***groups, int count)
{
    *groups = AllocList(count * sizeof(ShrapnelGroup *));
}

void VehicleObstacle_TypeInit__FP8MobyType(MobyType *type)
{
    Moby *counted;
    Moby *moby;
    Moby *mobyEnd;
    ObstacleList *list;
    ObstacleList *listEnd;
    int i;

    if (G_levelId.id == 8) {
        D_L08_00322508 = -1.0f;
    } else {
        D_L08_00322508 = 3.0f;
    }
    if (G_levelId.id == 17) {
        FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(0x32);
    }
    D_L08_001F06EC.type = type;

    mobyEnd = type->mobys + type->numMobys;
    for (counted = type->mobys; counted != mobyEnd; counted++) {
        D_L08_00322510[counted->section - 1].count++;
    }

    listEnd = &D_L08_00322510[NUM_SECTIONS];
    for (list = D_L08_00322510; list != listEnd; list++) {
        list->mobys = AllocList(list->count * sizeof(Moby *));
        list->count = 0;
    }

    for (moby = type->mobys; moby != mobyEnd; moby++) {
        ObstacleList *l = &D_L08_00322510[moby->section - 1];
        l->mobys[l->count] = moby;
        l->count++;
    }

    AllocGroups(&D_L08_001F06E8.groups, type->numForms);
    for (i = 0; i < type->numForms; i++) {
        MobyForm *form = &type->forms[i];

        if (form->model != 0 && form->model->numParts != 0) {
            D_L08_001F06E8.groups[i] = AllocList(sizeof(ShrapnelGroup));
            if (G_levelId.id == 17) {
                LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(D_L08_001F06E8.groups[i], form, D_L08_001F0770);
                D_L08_001F06E8.groups[i]->field_24 = D_L08_00225098;
            } else {
                LWSHRAPNEL_GroupInit__FP16LWSHRAPNEL_GroupPC8MobyFormPC17LWSHRAPNEL_Config(D_L08_001F06E8.groups[i], form, D_L08_001F06F0);
            }
        } else {
            D_L08_001F06E8.groups[i] = 0;
        }
    }

    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(D_L08_001F0770);
    LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(D_L08_001F06F0);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(4);
}
