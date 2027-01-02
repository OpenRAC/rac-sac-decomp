/* func_L01_0B5BC0 -- 1008 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the visible static instances of every group in the list, sorted by
 * model. Instances fade in with their distance factor; opaque ones are packed
 * from the head of the instance buffer and translucent ones from its tail.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX43 {
    MATRIX3 rot;                            /* 0x00 */
    VEC3 pos;                               /* 0x24 */
} MATRIX43;

typedef struct Sphere {
    VEC3 pos;                               /* 0x00 */
    float radius;                           /* 0x0C */
} Sphere;

typedef struct ApeGeomDef ApeGeomDef;

typedef struct LWMODEL_PackedInstance {
    char data[1];
} LWMODEL_PackedInstance;

typedef struct LWMODEL_Material {
    char data[0x20];
} LWMODEL_Material;

typedef struct LWMODEL_File {
    char pad_00[0x14];
    LWMODEL_Material material;              /* 0x14 */
} LWMODEL_File;

typedef struct StaticObject {
    char pad_00[0xA0];
    unsigned long long unk_A0 : 41;         /* 0xA0 */
    unsigned long long alpha : 8;
    unsigned long long unk_A6 : 15;
} StaticObject;

typedef struct StaticInstance {
    MATRIX43 matrix;                        /* 0x00 */
    char pad_30[0x38];
    float distance;                         /* 0x68 */
    float scale;                            /* 0x6C */
    float visibleTime;                      /* 0x70 */
    char pad_74[0x8];
    unsigned int modelIndex;                /* 0x7C */
    StaticObject *object;                   /* 0x80 */
} StaticInstance;

typedef struct StaticGroup {
    struct StaticGroup *next;               /* 0x00 */
    char pad_04[0x8];
    StaticInstance *instances;              /* 0x0C */
    unsigned int count;                     /* 0x10 */
} StaticGroup;

typedef struct StaticSettings {
    char pad_00[0x7C];
    unsigned char resetHidden;              /* 0x7C */
} StaticSettings;

typedef struct StaticRenderer {
    char pad_00[0x8];
    StaticGroup *groups;                    /* 0x08 */
    char pad_0C[0x10];
    StaticSettings *settings;               /* 0x1C */
    LWMODEL_File *models;                   /* 0x20 */
    char pad_24[0x8];
    float fadeScale;                        /* 0x2C */
    float fadeRate;                         /* 0x30 */
} StaticRenderer;

typedef struct UberBOG {
    unsigned int color;                     /* 0x00 */
} UberBOG;

extern UberBOG *G_UberBOG;

extern void __introsort_loop__H3ZPUsZUsZi_X01X01PX11X21_v(unsigned short *first, unsigned short *last, unsigned short *type, int depth);
extern void __final_insertion_sort__H1ZPUs_X01X01_v(unsigned short *first, unsigned short *last);
extern Sphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const LWMODEL_File *model, const ApeGeomDef *geom);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const LWMODEL_File *model, int index);
extern LWMODEL_PackedInstance *LWMODEL_GetHeadInstance__Fv(void);
extern LWMODEL_PackedInstance *LWMODEL_GetTailInstance__Fv(void);
extern void LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(LWMODEL_PackedInstance *dst, const LWMODEL_File *model, const MATRIX43 *matrix, unsigned int color);
extern void MatrixMul__FP7MATRIX317MatrixOpScaleEnumPC7MATRIX3fff(MATRIX3 *dst, int op, const MATRIX3 *src, float x, float y, float z);
extern int DISPLAY_IsSphereVisible__FPC6Sphere(const Sphere *sphere);
extern int LWMODEL_Empty__FP22LWMODEL_PackedInstanceT0(LWMODEL_PackedInstance *head, LWMODEL_PackedInstance *tail);
extern void LWMODEL_PushInstances__FP22LWMODEL_PackedInstanceT0(LWMODEL_PackedInstance *head, LWMODEL_PackedInstance *tail);
extern void LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(int stage, LWMODEL_PackedInstance *instances, int count, const LWMODEL_File *model, const LWMODEL_Material *material, int unk_5, int unk_6);

static __inline__ int Log2(int n)
{
    int k;

    for (k = 0; n != 1; n >>= 1) {
        k++;
    }
    return k;
}

static __inline__ void SortKeys(unsigned short *first, unsigned short *last)
{
    if (first != last) {
        __introsort_loop__H3ZPUsZUsZi_X01X01PX11X21_v(first, last, 0, Log2(last - first) * 2);
        __final_insertion_sort__H1ZPUs_X01X01_v(first, last);
    }
}

/* A sort key holds the model index above the instance index. */
static __inline__ unsigned int KeyModel(unsigned int key)
{
    return key >> 8;
}

static __inline__ unsigned int KeyInstance(unsigned int key)
{
    return key & 0xFF;
}

static __inline__ void SetSphere(Sphere *sphere, const VEC3 *pos, float radius)
{
    sphere->pos.x = pos->x;
    sphere->pos.y = pos->y;
    sphere->pos.z = pos->z;
    sphere->radius = radius;
}

void func_L01_0B5BC0(StaticRenderer *self)
{
    unsigned short keys[64];
    MATRIX43 matrix;
    Sphere sphere;
    unsigned int color = G_UberBOG->color & 0xFFFFFF;
    StaticGroup *group;

    for (group = self->groups; group != 0; group = group->next) {
        StaticInstance *instances = group->instances;
        unsigned int count = group->count;
        int allOr = 0;
        int allAnd = -1;
        unsigned int i;
        unsigned short *key;
        unsigned short *end;
        float fadeRate;
        float fadeScale;

        for (i = 0; i != count; i++) {
            unsigned int modelIndex = instances[i].modelIndex;

            allAnd &= modelIndex;
            allOr |= modelIndex;
            keys[i] = (modelIndex << 8) | i;
        }
        if (allOr != allAnd) {
            SortKeys(keys, keys + count);
        }

        key = keys;
        end = keys + count;
        fadeRate = self->fadeRate;
        fadeScale = self->fadeScale;
        do {
            unsigned int modelIndex = KeyModel(*key);
            const LWMODEL_File *model = &self->models[modelIndex];
            const Sphere *bounds = LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(model, 0);
            const LWMODEL_Material *material = &model->material;
            float baseScale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(model, 0);
            float radius = bounds->radius;
            LWMODEL_PackedInstance *head = LWMODEL_GetHeadInstance__Fv();
            LWMODEL_PackedInstance *tail = LWMODEL_GetTailInstance__Fv();
            LWMODEL_PackedInstance *first;
            int opaqueCount;
            int fadedCount;

            do {
                StaticInstance *instance = &instances[KeyInstance(*key)];
                float distance = instance->distance;
                float instanceScale = instance->scale;
                float scale = instanceScale * baseScale;

                MatrixMul__FP7MATRIX317MatrixOpScaleEnumPC7MATRIX3fff(&matrix.rot, 0, &instance->matrix.rot, scale, scale, scale);
                matrix.pos = instance->matrix.pos;
                SetSphere(&sphere, &matrix.pos, instanceScale * radius);
                if (DISPLAY_IsSphereVisible__FPC6Sphere(&sphere)) {
                    LWMODEL_PackedInstance *dst;
                    unsigned int alpha;
                    int opacity;

                    instance->visibleTime = 75.0f;
                    if (LWMODEL_Empty__FP22LWMODEL_PackedInstanceT0(head, tail)) {
                        key = end;
                        break;
                    }
                    opacity = (int)((1.0f - distance * fadeScale) * fadeRate * 255.9f);
                    alpha = opacity;
                    if (alpha >= 255) {
                        dst = head++;
                        alpha = 255;
                    } else {
                        dst = --tail;
                    }
                    if (instance->object != 0) {
                        instance->object->alpha = alpha;
                    }
                    LWMODEL_PackInstance__FP22LWMODEL_PackedInstancePC12LWMODEL_FilePC8MATRIX43Ui(dst, model, &matrix, color | (alpha << 24));
                } else if (self->settings->resetHidden) {
                    instance->visibleTime = 0.0f;
                }
                key++;
            } while (key != end && KeyModel(*key) == modelIndex);

            first = LWMODEL_GetHeadInstance__Fv();
            opaqueCount = head - first;
            fadedCount = LWMODEL_GetTailInstance__Fv() - tail;
            LWMODEL_PushInstances__FP22LWMODEL_PackedInstanceT0(head, tail);
            if (opaqueCount != 0) {
                LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(0, first, opaqueCount, model, material, 0, 0);
            }
            if (fadedCount != 0) {
                LWMODEL_RenderStaticInstances__F15LWMODEL_StageIDP22LWMODEL_PackedInstanceiPC12LWMODEL_FilePC16LWMODEL_Materialii(1, tail, fadedCount, model, material, 0, 0);
            }
        } while (key != end);
    }
}
