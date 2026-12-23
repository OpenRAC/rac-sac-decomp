/* __17AglEmitProperties -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the settings of a particle emitter with their default values and no
 * particle modules.
 */

typedef struct RefPointer {
    void *object;
} RefPointer;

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
    void *renderObj;                        /* 0x40 */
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

extern RefPointer *__t10ApeTRefPtr1Z11AglIPtlInit(RefPointer *self);
extern RefPointer *__t10ApeTRefPtr1Z16AglPtlColorTable(RefPointer *self);
extern RefPointer *__t10ApeTRefPtr1Z16AglPtlScaleTable(RefPointer *self);
extern RefPointer *__t10ApeTRefPtr1Z11AglPtlMover(RefPointer *self);
extern RefPointer *__t10ApeTRefPtr1Z13AglPtlRotator(RefPointer *self);
extern RefPointer *__t10ApeTRefPtr1Z12AglPtlUVAnim(RefPointer *self);
extern RefPointer *__t10ApeTRefPtr1Z17AglPtlConstrainer(RefPointer *self);
extern RefPointer *__as__t10ApeTRefPtr1Z11AglIPtlInitP11AglIPtlInit(RefPointer *self, void *object);
extern RefPointer *__as__t10ApeTRefPtr1Z16AglPtlColorTableP16AglPtlColorTable(RefPointer *self, void *object);
extern RefPointer *__as__t10ApeTRefPtr1Z16AglPtlScaleTableP16AglPtlScaleTable(RefPointer *self, void *object);
extern RefPointer *__as__t10ApeTRefPtr1Z13AglPtlRotatorP13AglPtlRotator(RefPointer *self, void *object);
extern RefPointer *__as__t10ApeTRefPtr1Z12AglPtlUVAnimP12AglPtlUVAnim(RefPointer *self, void *object);
extern RefPointer *__as__t10ApeTRefPtr1Z17AglPtlConstrainerP17AglPtlConstrainer(RefPointer *self, void *object);

AglEmitProperties *__17AglEmitProperties(AglEmitProperties *self)
{
    self->refCount = 1;
    __t10ApeTRefPtr1Z11AglIPtlInit(&self->init);
    __t10ApeTRefPtr1Z16AglPtlColorTable(&self->colorTable);
    __t10ApeTRefPtr1Z16AglPtlScaleTable(&self->scaleTable);
    __t10ApeTRefPtr1Z11AglPtlMover(&self->mover);
    __t10ApeTRefPtr1Z13AglPtlRotator(&self->rotator);
    __t10ApeTRefPtr1Z12AglPtlUVAnim(&self->uvAnim);
    __t10ApeTRefPtr1Z17AglPtlConstrainer(&self->constrainer);
    self->unk_04 = 0.0f;
    self->unk_08 = 0.0f;
    self->unk_0C = 1.0f;
    self->unk_10[0] = 0.0f;
    self->unk_10[1] = 0.0f;
    self->unk_10[2] = 0.0f;
    self->unk_10[3] = 0.0f;
    self->unk_10[4] = 0.0f;
    self->unk_24 = 0;
    __as__t10ApeTRefPtr1Z11AglIPtlInitP11AglIPtlInit(&self->init, 0);
    __as__t10ApeTRefPtr1Z16AglPtlColorTableP16AglPtlColorTable(&self->colorTable, 0);
    __as__t10ApeTRefPtr1Z16AglPtlScaleTableP16AglPtlScaleTable(&self->scaleTable, 0);
    __as__t10ApeTRefPtr1Z13AglPtlRotatorP13AglPtlRotator(&self->rotator, 0);
    __as__t10ApeTRefPtr1Z12AglPtlUVAnimP12AglPtlUVAnim(&self->uvAnim, 0);
    __as__t10ApeTRefPtr1Z17AglPtlConstrainerP17AglPtlConstrainer(&self->constrainer, 0);
    self->flag0 = 0;
    self->flag1 = 1;
    self->flag2 = 0;
    self->renderObj = 0;
    self->renderType = 0;
    self->unk_27 = 0;
    self->unk_28 = 0;
    self->unk_4C = 0.0f;
    self->unk_50 = 0.0f;
    self->unk_30 = -50.0f;
    self->unk_44 = 1.0f;
    self->unk_48 = 1.0f;
    self->unk_2C = -3.0f;
    self->unk_34 = -50.0f;
    self->unk_38 = 5.0f;
    return self;
}
