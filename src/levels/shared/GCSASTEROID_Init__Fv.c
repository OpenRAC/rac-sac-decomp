/* GCSASTEROID_Init__Fv -- 1240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a troupe for every asteroid form that is placed in the level, with
 * fragment troupes for its model parts, then fills one payload record for
 * each active asteroid spawner and registers the fire and smoke system.
 */

typedef unsigned int u32;

typedef struct {
    char pad_00[0x18];
} ModelPart;                    /* size 0x18 */

typedef struct {
    ModelPart *parts;           /* 0x00 */
    u32 partCount;              /* 0x04 */
} Model;

typedef struct {
    int unk_00;
    Model *model;               /* 0x04 */
} ModelSet;

typedef struct {
    int unk_00;
    void *geom;                 /* 0x04 */
    char pad_08[0xC];
    void *collision;            /* 0x14 */
    ModelSet *models;           /* 0x18 */
    char pad_1C[0x18];
} MobyForm;                     /* size 0x34 */

typedef struct {
    char pad_00[0x40];
    void *type;                 /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x1F];
    u32 flags;                  /* 0x64 */
    char pad_68[0x18];
} Moby;                         /* size 0x80 */

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;            /* 0x04 */
    int unk_08;
    Moby *mobys;                /* 0x0C */
    char pad_10[0x2C];
    int mobyCount;              /* 0x3C */
    char pad_40[8];
    unsigned char formCount;    /* 0x48 */
} MobyType;

typedef struct {
    char pad_00[0x48];
} AsteroidTroupe;               /* size 0x48 */

typedef struct {
    char pad_00[0x68];
} FragTroupe;                   /* size 0x68 */

typedef struct {
    int unk_00;
    int kind;                   /* 0x04 */
    void (*process)(void *payload, const void *point);  /* 0x08 */
    char pad_0C[0x30];
    float time;                 /* 0x3C */
    char pad_40[0x2C];
    u32 seed;                   /* 0x6C */
    int index;                  /* 0x70 */
    int unk_74;
} AsteroidPayload;              /* size 0x78 */

typedef struct {
    char pad_00[0x50];
} AsteroidSpawner;

typedef struct {
    u32 handle;
} Material;

struct GcsBlock {
    char pad_00[0x44098];
    AsteroidTroupe *troupes;    /* 0x44098 */
    int troupeCount;            /* 0x4409C */
    AsteroidPayload *payloads;  /* 0x440A0 */
    int payloadCount;           /* 0x440A4 */
    int indexedCount;           /* 0x440A8 */
};

extern struct GcsBlock g_gcs;
extern int g_ParticleTextureHandles[];
extern char D_L24_0025AC08[];
extern u32 D_L24_00223D1C;

extern MobyType *MOBY_GetType__FUi(u32 id);
extern void *memset(void *dst, int value, u32 size);
extern int rand(void);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int alignment);
extern void LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(Material *mat, u32 a, u32 b, int c);
extern void GCSWORLD_RegisterCollisionMesh__FPC13CollisionMesh(void *mesh);
extern void GCSASTEROID_CreateTroupe__FP18GCSASTEROID_TroupePC16LWMODEL_MaterialPC8MobyFormP14GCSFRAG_Troupei(
    AsteroidTroupe *troupe, const Material *mat, const MobyForm *form, FragTroupe *frags, int fragCount);
extern void GCSFRAG_CreateTroupeFromPart__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC10ApeGeomDefPC8MGD_Part(
    FragTroupe *troupe, const Material *mat, const void *config, const void *geom, const ModelPart *part);
extern void GCSASTEROID_PayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint(void *payload, const void *point);
extern void GCS_Asteroid_GetSpawnerFromMoby__FP19GCS_AsteroidSpawnerPC4MobyUi(AsteroidSpawner *spawner, const Moby *moby, u32 seed);
extern void GCSASTEROID_Refresh__FP19GCS_AsteroidPayloadPC4MobyPC19GCS_AsteroidSpawner(
    AsteroidPayload *payload, const Moby *moby, const AsteroidSpawner *spawner);
extern u32 DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern u32 GCS_FIRESMOKE_RegisterSystem__FUi(u32 material);

/* A C++ bool result, returned by value. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsActive(const Moby *moby)
{
    Bool active;

    active.value = 0;
    if (moby->flags & 1) {
        active.value = moby->type != 0;
    }
    return active;
}

static __inline__ u32 GetPartCount(const MobyForm *form)
{
    ModelSet *models = form->models;
    u32 count;

    if (models == 0) {
        count = 0;
    } else {
        Model *model = models->model;
        count = model != 0 ? model->partCount : 0;
    }
    return count;
}

#define ALLOC_ARRAY(type, count)                                                    \
    ((count) * sizeof(type) != 0                                                    \
         ? (type *)_Alloc__6ApeMemUi10ApeMemPooli((count) * sizeof(type), 0, 0x10)  \
         : 0)

void GCSASTEROID_Init__Fv(void)
{
    unsigned char used[0x80];
    AsteroidSpawner spawner;
    Material mat;
    MobyType *type;
    MobyForm *forms;
    Moby *begin;
    Moby *end;
    Moby *moby;
    Moby *other;
    Moby *source;
    unsigned char *flag;
    unsigned char *flagEnd;
    int formCount;
    int troupeCount;
    int fragCount;
    int activeCount;
    int indexedCount;
    AsteroidTroupe *troupes;
    AsteroidTroupe *troupe;
    FragTroupe *frags;
    FragTroupe *frag;
    AsteroidPayload *payload;
    int i;
    int k;

    g_gcs.troupes = 0;
    g_gcs.troupeCount = 0;
    type = MOBY_GetType__FUi(0x35828482);
    if (type == 0) {
        return;
    }
    forms = type->forms;
    formCount = type->formCount;
    begin = type->mobys;
    end = begin + type->mobyCount;

    memset(used, 0, formCount);
    for (moby = begin; moby != end; moby++) {
        if (IsActive(moby).value) {
            used[moby->form] = 1;
        }
    }
    troupeCount = 0;
    for (flag = used, flagEnd = used + formCount; flag != flagEnd; flag++) {
        troupeCount += *flag;
    }
    if (troupeCount == 0) {
        return;
    }
    fragCount = 0;
    for (i = 0; i < formCount; i++) {
        if (used[i]) {
            fragCount += GetPartCount(&forms[i]);
        }
    }

    LWMODEL_MaterialCreate__FP16LWMODEL_MaterialUiUib(&mat, 0xFFFFFFFF, 0xFFFFFFFF, 1);
    troupes = ALLOC_ARRAY(AsteroidTroupe, troupeCount);
    frags = ALLOC_ARRAY(FragTroupe, fragCount);
    troupe = troupes;
    frag = frags;
    for (k = 0; k != formCount; k++) {
        if (used[k]) {
            MobyForm *form = &forms[k];
            void *geom = form->geom;
            u32 partCount = GetPartCount(form);

            if (form->collision != 0) {
                GCSWORLD_RegisterCollisionMesh__FPC13CollisionMesh(form->collision);
            }
            GCSASTEROID_CreateTroupe__FP18GCSASTEROID_TroupePC16LWMODEL_MaterialPC8MobyFormP14GCSFRAG_Troupei(
                troupe, &mat, form, frag, partCount);
            if (partCount != 0) {
                ModelPart *parts = form->models->model->parts;
                u32 j;

                for (j = 0; j != partCount; j++) {
                    GCSFRAG_CreateTroupeFromPart__FP14GCSFRAG_TroupePC16LWMODEL_MaterialPC14GCSFRAG_ConfigPC10ApeGeomDefPC8MGD_Part(
                        frag, &mat, D_L24_0025AC08, geom, &parts[j]);
                    frag++;
                }
            }
            troupe++;
        }
    }
    g_gcs.troupes = troupes;
    g_gcs.troupeCount = troupeCount;

    activeCount = 0;
    for (other = begin; other != end; other++) {
        activeCount += IsActive(other).value;
    }
    g_gcs.payloadCount = activeCount;
    g_gcs.payloads = ALLOC_ARRAY(AsteroidPayload, activeCount);

    indexedCount = 0;
    payload = g_gcs.payloads;
    for (source = begin; source != end; source++) {
        if (IsActive(source).value) {
            payload->unk_00 = 0;
            payload->kind = 6;
            payload->process = GCSASTEROID_PayloadProcess__FP11GCS_PayloadPC14GCS_CurvePoint;
            payload->seed = rand();
            payload->unk_74 = 0;
            GCS_Asteroid_GetSpawnerFromMoby__FP19GCS_AsteroidSpawnerPC4MobyUi(&spawner, source, payload->seed);
            GCSASTEROID_Refresh__FP19GCS_AsteroidPayloadPC4MobyPC19GCS_AsteroidSpawner(payload, source, &spawner);
            if (payload->time != 1.0e30f) {
                payload->index = indexedCount++;
            } else {
                payload->index = -1;
            }
            payload++;
        }
    }
    g_gcs.indexedCount = indexedCount;

    D_L24_00223D1C = GCS_FIRESMOKE_RegisterSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            0x18, g_ParticleTextureHandles[0x58], 0, 1, 1, 1, 0, 7, 10, 2));
}
