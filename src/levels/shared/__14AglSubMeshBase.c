/* __14AglSubMeshBase -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs an empty sub-mesh without material, buffers or vertex declaration and gives
 * it the next sort number.
 */

/* One virtual method: the adjustment of the object, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeBaseObj {
    short refCount;                 /* 0x00 */
    unsigned int type : 6;          /* 0x02 */
    unsigned int id : 22;           /* 0x04 */
    unsigned int flags : 4;
    void *tag;                      /* 0x08 */
    const VMethod *vtbl;            /* 0x0C */
} ApeBaseObj;

typedef struct AgxBuffer {
    char *data;                     /* 0x00 */
    unsigned int sizeFlags;         /* 0x04: low 28 bits size, top 4 bits flags */
} AgxBuffer;

typedef struct AglSubMeshBase {
    ApeBaseObj base;                /* 0x00 */
    void *material;                 /* 0x10 */
    const char *name;               /* 0x14 */
    AgxBuffer vertices;             /* 0x18 */
    unsigned int numVerts;          /* 0x20 */
    AgxBuffer indices;              /* 0x24 */
    unsigned int numIndices;        /* 0x2C */
    void *decl;                     /* 0x30 */
    void *weights;                  /* 0x34 */
    int primType;                   /* 0x38 */
    unsigned int sortID;            /* 0x3C */
    char pad_40[4];
    float field_44;                 /* 0x44 */
    unsigned char field_48;         /* 0x48 */
} AglSubMeshBase;

/* The static members of the classes. */
typedef struct ApeBaseObjStatics {
    unsigned int uniqueID;
} ApeBaseObjStatics;

typedef struct AglSubMeshStatics {
    unsigned int sortID;
} AglSubMeshStatics;

extern const VMethod _vt$10ApeBaseObj[];
extern const VMethod _vt$14AglSubMeshBase[];
extern ApeBaseObjStatics _10ApeBaseObj$s_uniqueID;
extern AglSubMeshStatics _14AglSubMeshBase$s_sortID;
extern const char D_FE_00128D48[];  /* "SubMeshName:Not set" */

extern void *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void **self, void *tag);
extern void *__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(void **self, void *material);

static __inline__ void ConstructBaseObj(ApeBaseObj *self, int type)
{
    self->refCount = 1;
    self->vtbl = _vt$10ApeBaseObj;
    self->type = type;
    self->id = ++_10ApeBaseObj$s_uniqueID.uniqueID;
    self->flags = 0;
    __t10ApeTRefPtr1Z6ApeTagP6ApeTag(&self->tag, 0);
}

static __inline__ void ConstructBuffer(AgxBuffer *self)
{
    self->data = 0;
    self->sizeFlags = 0x10000000;
}

AglSubMeshBase *__14AglSubMeshBase(AglSubMeshBase *self)
{
    ConstructBaseObj(&self->base, 2);
    self->base.vtbl = _vt$14AglSubMeshBase;
    __t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(&self->material, 0);
    ConstructBuffer(&self->vertices);
    self->numVerts = 0;
    ConstructBuffer(&self->indices);
    self->numIndices = 0;
    self->decl = 0;
    self->weights = 0;
    self->primType = 4;
    self->sortID = _14AglSubMeshBase$s_sortID.sortID++;
    self->field_44 = 1.0f;
    self->name = D_FE_00128D48;
    self->field_48 = 0;
    return self;
}
