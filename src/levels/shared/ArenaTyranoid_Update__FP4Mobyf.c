/* ArenaTyranoid_Update__FP4Mobyf -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the tyranoid's state machine; the large form is scaled to normal size meanwhile
 * and back afterwards.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct ArenaStateMachine {
    int unk_00;
} ArenaStateMachine;

typedef struct TyranoidState {
    char pad_00[0x84];
    ArenaStateMachine machine;      /* 0x84 */
} TyranoidState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    TyranoidState *state;           /* 0x58 */
} Moby;

extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern void Update__17ArenaStateMachinef(ArenaStateMachine *self, float deltaTime);

void ArenaTyranoid_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    TyranoidState *state = self->state;
    int isLarge = self->type->forms[self->form].id == 0xB959F1EE;

    if (isLarge) {
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 1.0f / 1.8f, 1.0f / 1.8f, 1.0f / 1.8f);
    }
    Update__17ArenaStateMachinef(&state->machine, deltaTime);
    if (isLarge) {
        MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, 1.8f, 1.8f, 1.8f);
    }
}
