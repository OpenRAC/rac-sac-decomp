/* CrateShared_TroupeCreate__FP18CrateShared_TroupePC18CrateShared_ConfigPC8MobyType -- 744 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a crate troupe: sorts its mobys into cells, creates one light-weight
 * model file per form with room for the fullest cell, and picks its fog setup.
 * The second function only returns 0.
 */

typedef struct ApeGeomDef ApeGeomDef;

typedef struct MobyForm {
    char pad_00[4];
    const ApeGeomDef *geom;         /* 0x04 */
    char pad_08[0x2C];
} MobyForm;

typedef struct Moby {
    char pad_00[0x44];
    unsigned char form;             /* 0x44 */
    char pad_45[0x37];
    int unk_7C;                     /* 0x7C */
} Moby;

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

typedef struct LWInstance {
    char pad_00[0x10];
} LWInstance;

typedef struct LWMODEL_File {
    char pad_00[0x14];
    LWInstance *instances;          /* 0x14 */
    char pad_18[4];
    int numInstances;               /* 0x1C */
} LWMODEL_File;

typedef struct CrateEntry {
    int unk_00;                     /* 0x00 */
    int unk_04;                     /* 0x04 */
} CrateEntry;

typedef struct CrateShared_Config {
    float cellSize;                 /* 0x00 */
    unsigned char dimmed;           /* 0x04 */
} CrateShared_Config;

typedef struct CrateCells {
    unsigned short *starts;         /* 0x00 */
    unsigned char *indices;         /* 0x04 */
    int width;                      /* 0x08 */
    int depth;                      /* 0x0C */
} CrateCells;

typedef struct CrateShared_Troupe {
    const CrateShared_Config *config;   /* 0x00 */
    const MobyType *type;           /* 0x04 */
    LWMODEL_File *files;            /* 0x08 */
    CrateEntry *entries;            /* 0x0C */
    CrateCells cells;               /* 0x10 */
    char pad_20[0x24];
    unsigned int fogColor;          /* 0x44 */
    int fogNear;                    /* 0x48 */
    int fogFar;                     /* 0x4C */
} CrateShared_Troupe;

typedef struct CrateSharedGlobals {
    char pad_00[0x18];
    int fogNear;                    /* 0x18 */
    char pad_1C[4];
    int fogFar;                     /* 0x20 */
    char pad_24[4];
    unsigned char ready;            /* 0x28 */
} CrateSharedGlobals;

typedef struct UberBOG {
    unsigned int fogColor;          /* 0x00 */
    int fogNear;                    /* 0x04 */
    char pad_08[4];
    int fogFar;                     /* 0x0C */
} UberBOG;

typedef struct UberBOGHolder {
    UberBOG *current;               /* 0x00 */
} UberBOGHolder;

extern CrateSharedGlobals g_crateShared;
extern UberBOGHolder G_UberBOG;
extern void func_L01_118528(void);
extern void func_L01_118090(CrateCells *cells, Moby *mobys, int numMobys, float cellSize);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(LWMODEL_File *file, const ApeGeomDef *geom);

static __inline__ void *AllocLevel(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 0x10) : 0;
}

/* Most mobys of one form that share a cell. */
static __inline__ int MaxInCell(const CrateShared_Troupe *self, const Moby *mobys, int form)
{
    const unsigned short *cell = self->cells.starts;
    const unsigned short *end = cell + self->cells.width * self->cells.depth;
    int most = 0;

    for (; cell != end; cell++) {
        const unsigned char *index = self->cells.indices + cell[0];
        const unsigned char *last = self->cells.indices + cell[1];
        int count = 0;

        for (; index != last; index++) {
            const Moby *moby = &mobys[*index];

            if (moby->form == form) {
                count++;
            }
        }
        if (count >= most) {
            most = count;
        }
    }
    return most;
}

void CrateShared_TroupeCreate__FP18CrateShared_TroupePC18CrateShared_ConfigPC8MobyType(
    CrateShared_Troupe *self, const CrateShared_Config *config, const MobyType *type)
{
    Moby *mobys;
    Moby *moby;
    Moby *mobysEnd;
    MobyForm *forms;
    LWMODEL_File *files;
    LWInstance *instances;
    LWInstance *next;
    CrateEntry *entries;
    CrateEntry *entry;
    CrateEntry *entriesEnd;
    int numMobys;
    int numForms;
    int total;
    int i;
    int j;

    if (!g_crateShared.ready) {
        func_L01_118528();
    }
    numMobys = type->numMobys;
    mobys = type->mobys;
    mobysEnd = mobys + numMobys;
    for (moby = mobys; moby != mobysEnd; moby++) {
        moby->unk_7C = 0;
    }
    func_L01_118090(&self->cells, mobys, numMobys, config->cellSize);

    numForms = type->numForms;
    forms = type->forms;
    files = AllocLevel(numForms * sizeof(LWMODEL_File));
    total = 0;
    for (i = 0; i != numForms; i++) {
        LWMODEL_File *file = &files[i];
        int most;

        LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(file, forms[i].geom);
        most = MaxInCell(self, mobys, i);
        file->numInstances = most;
        total += most;
    }

    instances = AllocLevel(total * sizeof(LWInstance));
    for (j = 0, next = instances; j != numForms; j++) {
        files[j].instances = next;
        next += files[j].numInstances;
    }

    entries = AllocLevel(numMobys * sizeof(CrateEntry));
    entriesEnd = entries + numMobys;
    for (entry = entries; entry != entriesEnd; entry++) {
        entry->unk_04 = 0;
    }

    self->type = type;
    self->files = files;
    self->entries = entries;
    self->config = config;
    if (config->dimmed) {
        self->fogColor = (G_UberBOG.current->fogColor & 0xFEFEFE) >> 1;
        self->fogNear = g_crateShared.fogNear;
        self->fogFar = g_crateShared.fogFar;
    } else {
        self->fogColor = G_UberBOG.current->fogColor;
        self->fogNear = G_UberBOG.current->fogNear;
        self->fogFar = G_UberBOG.current->fogFar;
    }
}

/* Always 0; nothing in the module calls it by name. */
int func_L01_118998(void)
{
    return 0;
}
