/* ExpatGondola_PostAnimCallback__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Carries the enemy along with the gondola it stands on, unless that is one
 * that does not move, then runs the callbacks of the state machine and the effects.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MATRIX43 {
    float row[4][3];
} MATRIX43;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct StateMachine {
    char pad_00[0x30];
} StateMachine;

typedef struct EffectCallbackManager {
    int unk_00;
} EffectCallbackManager;

typedef struct ExpatGondolaContent {
    char pad_00[0x28];
    StateMachine machine;           /* 0x028 */
    char pad_58[0x98];
    Moby *gondola;                  /* 0x0F0 */
    MATRIX43 gondolaMatrix;         /* 0x0F4 */
    MATRIX43 localMatrix;           /* 0x124 */
    char pad_154[0x17C];
    EffectCallbackManager effects;  /* 0x2D0 */
} ExpatGondolaContent;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    ExpatGondolaContent *content;   /* 0x58 */
};

extern int Lvl04ChaseGondola_IsGondolaMoving__FP4Moby(Moby *gondola);
extern void MatrixMul__FP7MATRIX4PC8MATRIX43PC7MATRIX4(MATRIX4 *dst, const MATRIX43 *a,
    const MATRIX4 *b);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *dst, const MATRIX4 *src);
extern void ExpatGondola_Moved__FP4Moby(Moby *self);
extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *machine, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(EffectCallbackManager *manager,
    Moby *moby);

/* Only the chase gondola can stand still. */
static __inline__ int IsGondolaMoving(Moby *gondola)
{
    if (gondola->type->id == 0xA30B6DFC)
        return Lvl04ChaseGondola_IsGondolaMoving__FP4Moby(gondola);
    return 1;
}

void ExpatGondola_PostAnimCallback__FP4Moby(Moby *self)
{
    ExpatGondolaContent *content = self->content;

    if (content->gondola != 0 && IsGondolaMoving(content->gondola)) {
        MatrixMul__FP7MATRIX4PC8MATRIX43PC7MATRIX4(&self->matrix, &content->localMatrix,
            &content->gondola->matrix);
        VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&content->gondolaMatrix, &content->gondola->matrix);
        ExpatGondola_Moved__FP4Moby(self);
    }
    PostAnimCallback__12StateMachineP4Moby(&content->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&content->effects, self);
}
