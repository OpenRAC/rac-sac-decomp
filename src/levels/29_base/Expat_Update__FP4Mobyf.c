/* Expat_Update__FP4Mobyf -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame update of the expat: switches its form with the cheat, runs the
 * state machine and moves the content's word at 0x30 from 1 to 2.
 */

typedef struct MobyForm {
    char pad_00[4];
    void *geometry;                 /* 0x04 */
    char pad_08[0x2C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct ApeObjVtbl {
    char pad_00[0x48];
    short setGeometryDelta;         /* 0x48 */
    short setGeometryIndex;         /* 0x4A */
    void (*setGeometry)(void *self, void *geometry);    /* 0x4C */
} ApeObjVtbl;

typedef struct ApeObj {
    char pad_00[0xC];
    const ApeObjVtbl *vtbl;         /* 0x0C */
} ApeObj;

typedef struct StateMachine {
    char pad_00[0x30];
} StateMachine;

typedef struct ExpatContent {
    char pad_00[0x30];
    int unk_30;                     /* 0x30 */
    char pad_34[0x20];
    StateMachine machine;           /* 0x54 */
} ExpatContent;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[7];
    ApeObj *object;                 /* 0x4C */
    char pad_50[8];
    ExpatContent *content;          /* 0x58 */
} Moby;

extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern void Update__12StateMachinef(StateMachine *self, float dt);

void Expat_Update__FP4Mobyf(Moby *self, float dt)
{
    ExpatContent *content = self->content;
    unsigned char form = self->form;

    self->form = CHEAT_IsActive__FUi(9) != 0;
    if (form != self->form && self->object != 0) {
        ApeObj *object = self->object;

        object->vtbl->setGeometry((char *)object + object->vtbl->setGeometryDelta,
                                  self->type->forms[self->form].geometry);
    }
    Update__12StateMachinef(&content->machine, dt);
    if (content->unk_30 == 1)
        content->unk_30 = 2;
}
