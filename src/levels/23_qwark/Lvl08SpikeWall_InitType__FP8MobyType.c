/* Lvl08SpikeWall_InitType__FP8MobyType -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the collision box shared by the wall's forms and loads the models of
 * the wall and of its spikes.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct ApeGeomDef ApeGeomDef;
typedef struct LWMODEL_File LWMODEL_File;

typedef struct CollisionBox {
    VEC4 center;                    /* 0x00 */
    VEC3 size;                      /* 0x10 */
} CollisionBox;

typedef struct CollisionShape {
    int kind;                       /* 0x00 */
    CollisionBox box;               /* 0x04 */
} CollisionShape;

typedef struct CollisionInfo {
    unsigned char count;            /* 0x00 */
    CollisionShape *shapes;         /* 0x04 */
} CollisionInfo;

typedef struct MobyForm {
    char pad_00[4];
    const ApeGeomDef *geom;         /* 0x04 */
    char pad_08[4];
    CollisionInfo *collision;       /* 0x0C */
    char pad_10[0x10];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x40];
    unsigned char formCount;        /* 0x48 */
} MobyType;

extern const VEC3 g_zeroVec3;
extern CollisionShape D_L23_00340D50;
extern CollisionInfo D_L23_00340D48;
extern LWMODEL_File D_L23_00340D18;
extern LWMODEL_File D_L23_00340D30;
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(LWMODEL_File *file,
    const ApeGeomDef *geom);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void InitBox(CollisionBox *box, float width, float height, float depth)
{
    Copy((VEC3 *)&box->center, &g_zeroVec3);
    Set(&box->size, width, height, depth);
}

static __inline__ void ScaleBox(CollisionBox *box, float scale)
{
    box->size.x *= scale;
    box->size.y *= scale;
}

void Lvl08SpikeWall_InitType__FP8MobyType(MobyType *type)
{
    unsigned int i;

    D_L23_00340D50.kind = 5;
    InitBox(&D_L23_00340D50.box, 0.5f, 0.5f, 0.17f);
    ScaleBox(&D_L23_00340D50.box, 1.5f);
    D_L23_00340D48.count = 1;
    D_L23_00340D48.shapes = &D_L23_00340D50;

    for (i = 0; i < type->formCount; i++) {
        if (type->forms[i].id == 0x18ECD83A)
            LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(&D_L23_00340D18,
                type->forms[i].geom);
        if (type->forms[i].id == 0xF62113D5)
            LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(&D_L23_00340D30,
                type->forms[i].geom);
        type->forms[i].collision = &D_L23_00340D48;
    }
}
