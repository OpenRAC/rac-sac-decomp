/* BREAKABLE_Init__Fv -- 1876 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the breakable scenery of a level: picks the bolt budget, collects
 * the object classes that can break, builds a moby type and the shrapnel forms
 * for them and creates one breakable for every placed instance.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned char c[8];
} SOUND_ASSET_HANDLE;

typedef struct SoundRef {
    int unk_00;
    unsigned int bank;      /* 0x04 */
    unsigned int id;        /* 0x08 */
} SoundRef;

typedef struct Material {
    unsigned int unk_00;
} Material;

/* One piece a class breaks into. */
typedef struct Piece {
    VEC3 pos;               /* 0x00 */
    float scale;            /* 0x0C */
    char pad_10[8];
} Piece;

typedef struct PieceList {
    Piece *pieces;          /* 0x00 */
    int count;              /* 0x04 */
    VEC3 offset;            /* 0x08 */
} PieceList;

typedef struct BreakInfo {
    int unk_00;
    PieceList *list;        /* 0x04 */
} BreakInfo;

typedef struct ApeGeom {
    char pad_00[0x5C];
    VEC4 bounds;            /* 0x5C */
} ApeGeom;

typedef struct Transform {
    float m[16];
} Transform;

/* An instance as the level data stores it; its size varies. */
typedef struct PlacedObject {
    Transform matrix;       /* 0x00 */
    char pad_40[0x22];
    unsigned char extraCount; /* 0x62 */
    char pad_63[1];
} PlacedObject;

typedef struct ObjectClass {
    int soundClass;         /* 0x00 */
    unsigned int meshId;    /* 0x04 */
    ApeGeom *geom;          /* 0x08 */
    BreakInfo *breakInfo;   /* 0x0C */
    PlacedObject *placed;   /* 0x10 */
    int placedCount;        /* 0x14 */
} ObjectClass;

typedef struct UberBOG {
    char pad_00[0x24];
    ObjectClass *classes;   /* 0x24 */
    int classCount;         /* 0x28 */
} UberBOG;

typedef struct Collision {
    int unk_00;
    VEC4 center;            /* 0x04 */
    float radius;           /* 0x14 */
    char pad_18[0x10];
    unsigned char partCount; /* 0x28 */
    char pad_29[3];
    struct Collision *parts; /* 0x2C */
} Collision;

typedef struct Form {
    char pad_00[0x10];
    void *collision;        /* 0x10 */
    ApeGeom *geom;          /* 0x14 */
    char pad_18[0x1C];
} Form;

typedef struct MobyType {
    int unk_00;
    Form *forms;            /* 0x04 */
    char pad_08[0x18];
    int unk_20;             /* 0x20 */
    char pad_24[0x24];
    unsigned char formCount; /* 0x48 */
    char pad_49[7];
} MobyType;

typedef struct ShrapnelForm {
    char pad_00[0x34];
} ShrapnelForm;

typedef struct BreakableClass {
    int firstForm;          /* 0x00 */
    int formCount;          /* 0x04 */
    int pickup;             /* 0x08 */
    SOUND_ASSET_HANDLE sound; /* 0x0C */
} BreakableClass;

typedef struct Breakable {
    Transform matrix;       /* 0x00 */
    MobyType *type;         /* 0x40 */
    unsigned char form;     /* 0x44 */
    char pad_45[1];
    short placedOffset;     /* 0x46 */
} Breakable;

typedef struct BreakableManager {
    BreakableClass *classes; /* 0x000 */
    int classCount;         /* 0x004 */
    unsigned char classIndex[0x100]; /* 0x008 */
    Breakable *breakables;  /* 0x108 */
    int breakableCount;     /* 0x10C */
    float boltsPerBreakable; /* 0x110 */
    char pad_114[8];
    char troupe[0x3C];      /* 0x11C */
} BreakableManager;

extern int g_breakable_inited;
extern int g_breakable_boltTotal;
extern BreakableManager g_breakable;
extern int G_levelId;
extern UberBOG *G_UberBOG;
extern int D_L01_00293E90[];
extern MobyType D_L01_00253FD8;
extern MobyType D_L01_0031B630;
extern char D_L01_00254028[];
extern char D_L01_00293F10[];
extern Form D_L01_00293F30;
extern VEC3 g_zeroVec3;

extern void func_L01_039970(void);
extern void func_L01_039918(void);
extern int func_L01_0398E0(ObjectClass *cls);
extern SoundRef *func_L01_039880(int soundClass);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void *GDEMESH_GetMesh__Fi(int index);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(Material *mat, unsigned int a, unsigned int b, int c);
extern void LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(void *config);
extern void LWSHRAPNEL_CreateTroupe__FP17LWSHRAPNEL_TroupePC17LWSHRAPNEL_ConfigPC15LWSHRAPNEL_FormiPC17LWSHRAPNEL_VTable(void *troupe, void *config, ShrapnelForm *forms, int count, void *vtable);
extern void LWSHRAPNEL_CreateForm__FP15LWSHRAPNEL_FormPC16LWMODEL_MaterialPC10ApeGeomDefifPC4VEC3T5(ShrapnelForm *form, Material *mat, void *geom, int part, float scale, const VEC3 *pos, const VEC3 *offset);
extern void LOADER_FindSound__FUiUi(SOUND_ASSET_HANDLE *found, unsigned int bank, unsigned int id);
extern void BREAKABLE_Reset__Fv(void);

static __inline__ int Clamp(int value, int low, int high)
{
    int result = value < high ? value : high;

    return result >= low ? result : low;
}

#define ALLOC_ARRAY(type, count) \
    ((type *)((count) * sizeof(type) != 0 ? _Alloc__6ApeMemUi10ApeMemPooli((count) * sizeof(type), 0, 16) : 0))


static __inline__ void LoadSound(SOUND_ASSET_HANDLE *out, unsigned int bank, unsigned int id)
{
    SOUND_ASSET_HANDLE found;

    LOADER_FindSound__FUiUi(&found, bank, id);
    *out = found;
}

static __inline__ void SetPoint(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

void BREAKABLE_Init__Fv(void)
{
    ObjectClass *classes;
    int i;
    int classCount;
    int count;
    int formCount;
    int breakableCount;

    g_breakable_inited = 1;
    func_L01_039970();
    if (g_breakable_boltTotal == -1) {
        int total = D_L01_00293E90[Clamp(G_levelId, 0, 30)];

        if (GLOBALVARS_IsInReplayMode__Fv()) {
            total *= 2;
        }
        g_breakable_boltTotal = total;
    }

    classes = G_UberBOG->classes;
    classCount = G_UberBOG->classCount;
    count = 0;
    formCount = 0;
    breakableCount = 0;
    for (i = 0; i < classCount; i++) {
        ObjectClass *cls = &classes[i];
        int pieceCount = 0;

        if (cls->meshId != 0xFFFFFFFF) {
            GDEMESH_GetMesh__Fi(cls->meshId);
            if (cls->breakInfo != 0 && cls->breakInfo->list != 0) {
                pieceCount = cls->breakInfo->list->count;
            }
        }
        if (pieceCount > 0 || func_L01_0398E0(cls) != -1) {
            formCount += pieceCount;
            g_breakable.classIndex[count] = i;
            count++;
            breakableCount += cls->placedCount;
        }
    }
    func_L01_039918();

    if (count > 0) {
        Collision *collisions;
        Form *forms;
        ShrapnelForm *shrapnelForms;
        ShrapnelForm *nextForm;
        Breakable *breakable;
        Material mat;
        int k;

        collisions = ALLOC_ARRAY(Collision, count);
        forms = ALLOC_ARRAY(Form, count);
        g_breakable.classes = ALLOC_ARRAY(BreakableClass, count);
        shrapnelForms = ALLOC_ARRAY(ShrapnelForm, formCount);
        g_breakable.breakables = ALLOC_ARRAY(Breakable, breakableCount);
        g_breakable.classCount = count;
        g_breakable.breakableCount = breakableCount;
        D_L01_00253FD8.forms = forms;
        D_L01_00253FD8.formCount = count;
        D_L01_0031B630 = D_L01_00253FD8;
        D_L01_0031B630.unk_20 = 0;

        LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(&mat, 0xFFFFFFFF, 0xFFFFFFFF, 1);
        LWSHRAPNEL_RefreshConfig__FP17LWSHRAPNEL_Config(D_L01_00254028);
        LWSHRAPNEL_CreateTroupe__FP17LWSHRAPNEL_TroupePC17LWSHRAPNEL_ConfigPC15LWSHRAPNEL_FormiPC17LWSHRAPNEL_VTable(g_breakable.troupe, D_L01_00254028, shrapnelForms, formCount, D_L01_00293F10);

        nextForm = shrapnelForms;
        for (i = 0; i < count; i++) {
            ObjectClass *cls = &classes[g_breakable.classIndex[i]];
            BreakInfo *info = cls->breakInfo;
            Collision *collision;
            Form *form;
            BreakableClass *breakableClass;
            SoundRef *sound;
            const VEC3 *offset;
            int pieceCount;
            VEC4 bounds;

            if (cls->geom != 0) {
                bounds = cls->geom->bounds;
            }
            collision = &collisions[i];
            form = &forms[i];
            collision->unk_00 = 0;
            SetPoint(&collision->center, &bounds);
            collision->radius = bounds.w;
            collision->partCount = 1;
            collision->parts = collision;

            *form = D_L01_00293F30;
            form->geom = cls->geom;
            if (cls->geom != 0) {
                form->collision = 0;
            } else {
                form->collision = &collision->partCount;
            }

            pieceCount = 0;
            offset = &g_zeroVec3;
            if (info != 0 && info->list != 0) {
                pieceCount = info->list->count;
                offset = &info->list->offset;
            }

            breakableClass = &g_breakable.classes[i];
            breakableClass->firstForm = nextForm - shrapnelForms;
            breakableClass->formCount = pieceCount;
            breakableClass->pickup = func_L01_0398E0(cls);
            sound = func_L01_039880(cls->soundClass);
            LoadSound(&breakableClass->sound, sound->bank, sound->id);

            if (pieceCount > 0) {
                void *mesh = GDEMESH_GetMesh__Fi(cls->meshId);
                int j;

                for (j = 0; j < pieceCount; j++) {
                    Piece *piece = &info->list->pieces[j];

                    LWSHRAPNEL_CreateForm__FP15LWSHRAPNEL_FormPC16LWMODEL_MaterialPC10ApeGeomDefifPC4VEC3T5(nextForm, &mat, mesh, j, piece->scale, &piece->pos, offset);
                    nextForm++;
                }
            }
        }

        breakable = g_breakable.breakables;
        for (k = 0; k < count; k++) {
            ObjectClass *cls = &classes[g_breakable.classIndex[k]];
            PlacedObject *placed = cls->placed;
            int placedCount = cls->placedCount;
            int j;

            for (j = 0; j < placedCount; j++) {
                unsigned int offset = (unsigned int)placed - (unsigned int)cls->placed;

                breakable->matrix = placed->matrix;
                breakable->type = &D_L01_00253FD8;
                breakable->form = k;
                breakable->placedOffset = offset >> 2;
                breakable++;
                placed = (PlacedObject *)((char *)placed + (placed->extraCount * 8 + sizeof(PlacedObject)));
            }
        }

        g_breakable.boltsPerBreakable = breakableCount != 0 ? (float)g_breakable_boltTotal / (float)breakableCount : 0.0f;
        BREAKABLE_Reset__Fv();
    }
}
