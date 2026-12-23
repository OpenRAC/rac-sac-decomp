/* Copy__17AglEmitPropertiesRC17AglEmitProperties -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the settings of another emitter, sharing its render object and its
 * particle modules.
 */

typedef struct RefPointer {
    void *object;
} RefPointer;

typedef struct AglSubMesh {
    unsigned short refCount;                /* 0x00 */
} AglSubMesh;

typedef struct AglMaterial {
    unsigned short refCount;                /* 0x00 */
} AglMaterial;

typedef struct AglEmitProperties {
    short refCount;                         /* 0x00 */
    float unk_04;                           /* 0x04 */
    float unk_08;                           /* 0x08 */
    float unk_0C;                           /* 0x0C */
    float unk_10[5];                        /* 0x10 */
    unsigned short unk_24;                  /* 0x24 */
    unsigned int flag0 : 1;                 /* 0x26 */
    unsigned int flag1 : 1;
    unsigned int flag2 : 1;
    unsigned char unk_27;                   /* 0x27 */
    unsigned char unk_28;                   /* 0x28 */
    float unk_2C;                           /* 0x2C */
    float unk_30;                           /* 0x30 */
    float unk_34;                           /* 0x34 */
    float unk_38;                           /* 0x38 */
    int renderType;                         /* 0x3C */
    union {
        AglMaterial *material;
        AglSubMesh *mesh;
    } renderObj;                            /* 0x40 */
    float unk_44;                           /* 0x44 */
    float unk_48;                           /* 0x48 */
    float unk_4C;                           /* 0x4C */
    float unk_50;                           /* 0x50 */
    RefPointer init;                        /* 0x54 */
    RefPointer colorTable;                  /* 0x58 */
    RefPointer scaleTable;                  /* 0x5C */
    RefPointer mover;                       /* 0x60 */
    RefPointer rotator;                     /* 0x64 */
    RefPointer uvAnim;                      /* 0x68 */
    RefPointer constrainer;                 /* 0x6C */
} AglEmitProperties;

extern RefPointer *__as__t10ApeTRefPtr1Z11AglIPtlInitRCt10ApeTRefPtr1Z11AglIPtlInit(RefPointer *self, const RefPointer *other);
extern RefPointer *__as__t10ApeTRefPtr1Z16AglPtlColorTableRCt10ApeTRefPtr1Z16AglPtlColorTable(RefPointer *self, const RefPointer *other);
extern RefPointer *__as__t10ApeTRefPtr1Z16AglPtlScaleTableRCt10ApeTRefPtr1Z16AglPtlScaleTable(RefPointer *self, const RefPointer *other);
extern RefPointer *__as__t10ApeTRefPtr1Z11AglPtlMoverRCt10ApeTRefPtr1Z11AglPtlMover(RefPointer *self, const RefPointer *other);
extern RefPointer *__as__t10ApeTRefPtr1Z13AglPtlRotatorRCt10ApeTRefPtr1Z13AglPtlRotator(RefPointer *self, const RefPointer *other);
extern RefPointer *__as__t10ApeTRefPtr1Z12AglPtlUVAnimRCt10ApeTRefPtr1Z12AglPtlUVAnim(RefPointer *self, const RefPointer *other);
extern RefPointer *__as__t10ApeTRefPtr1Z17AglPtlConstrainerRCt10ApeTRefPtr1Z17AglPtlConstrainer(RefPointer *self, const RefPointer *other);

void Copy__17AglEmitPropertiesRC17AglEmitProperties(AglEmitProperties *self, const AglEmitProperties *other)
{
    self->unk_04 = other->unk_04;
    self->unk_08 = other->unk_08;
    self->unk_0C = other->unk_0C;
    self->unk_24 = other->unk_24;
    self->flag0 = other->flag0;
    self->flag1 = other->flag1;
    self->flag2 = other->flag2;
    self->unk_27 = other->unk_27;
    self->unk_28 = other->unk_28;
    self->unk_2C = other->unk_2C;
    self->unk_30 = other->unk_30;
    self->unk_34 = other->unk_34;
    self->unk_38 = other->unk_38;
    self->renderType = other->renderType;
    switch (self->renderType) {
    case 0:
        self->renderObj.material = other->renderObj.material;
        self->renderObj.material->refCount++;
        break;
    case 1:
        self->renderObj.mesh = other->renderObj.mesh;
        self->renderObj.mesh->refCount++;
        break;
    }
    self->unk_44 = other->unk_44;
    self->unk_48 = other->unk_48;
    self->unk_4C = other->unk_4C;
    self->unk_50 = other->unk_50;
    __as__t10ApeTRefPtr1Z11AglIPtlInitRCt10ApeTRefPtr1Z11AglIPtlInit(&self->init, &other->init);
    __as__t10ApeTRefPtr1Z16AglPtlColorTableRCt10ApeTRefPtr1Z16AglPtlColorTable(&self->colorTable, &other->colorTable);
    __as__t10ApeTRefPtr1Z16AglPtlScaleTableRCt10ApeTRefPtr1Z16AglPtlScaleTable(&self->scaleTable, &other->scaleTable);
    __as__t10ApeTRefPtr1Z11AglPtlMoverRCt10ApeTRefPtr1Z11AglPtlMover(&self->mover, &other->mover);
    __as__t10ApeTRefPtr1Z13AglPtlRotatorRCt10ApeTRefPtr1Z13AglPtlRotator(&self->rotator, &other->rotator);
    __as__t10ApeTRefPtr1Z12AglPtlUVAnimRCt10ApeTRefPtr1Z12AglPtlUVAnim(&self->uvAnim, &other->uvAnim);
    __as__t10ApeTRefPtr1Z17AglPtlConstrainerRCt10ApeTRefPtr1Z17AglPtlConstrainer(&self->constrainer, &other->constrainer);
}
