/* HenchbotGondola_PostAnimCallback__FP4Moby -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Carries the henchbot along with the moving object it stands on, then runs the
 * callbacks of its state machine and of its effects.
 */

typedef struct State {
    struct State *next;             /* 0x00 */
    struct State *previous;         /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    void *owner;                    /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct MATRIX4 {
    float m[4][4];                  /* 0x00 */
} MATRIX4;

typedef struct MATRIX43 {
    float m[4][3];                  /* 0x00 */
} MATRIX43;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct HenchbotGondolaContent {
    char pad_00[0x2C];
    StateMachine machine;           /* 0x2C */
    char pad_40[0x54];
    struct Moby *carrier;           /* 0x94 */
    MATRIX43 carrierMatrix;         /* 0x98 */
    MATRIX43 localMatrix;           /* 0xC8 */
    char pad_F8[0x98];
    State jump;                     /* 0x190 */
    char pad_19C[0xA8];
    int effects;                    /* 0x244 */
} HenchbotGondolaContent;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    HenchbotGondolaContent *content;    /* 0x58 */
} Moby;

extern int IsExpatInAir__27HenchbotGondola_GondolaJump(State *self);
extern int Lvl04ChaseGondola_IsGondolaMoving__FP4Moby(Moby *moby);
extern void MatrixMul__FP7MATRIX4PC8MATRIX43PC7MATRIX4(MATRIX4 *out, const MATRIX43 *a,
    const MATRIX4 *b);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX4 *in);
extern void HenchbotGondola_Moved__FP4Moby(Moby *self);
extern void PostAnimCallback__12StateMachineP4Moby(StateMachine *machine, Moby *moby);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(void *effects, Moby *moby);

/* Only the chase gondola can stand still. */
static __inline__ int IsCarrierMoving(Moby *carrier)
{
    if (carrier->type->id == 0xA30B6DFC)
        return Lvl04ChaseGondola_IsGondolaMoving__FP4Moby(carrier);
    return 1;
}

void HenchbotGondola_PostAnimCallback__FP4Moby(Moby *self)
{
    HenchbotGondolaContent *content = self->content;

    if (content->carrier != 0
        && (content->machine.current != &content->jump
            || !IsExpatInAir__27HenchbotGondola_GondolaJump(&content->jump))
        && IsCarrierMoving(content->carrier)) {
        MatrixMul__FP7MATRIX4PC8MATRIX43PC7MATRIX4(&self->matrix, &content->localMatrix,
                                                   &content->carrier->matrix);
        VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&content->carrierMatrix, &content->carrier->matrix);
        HenchbotGondola_Moved__FP4Moby(self);
    }
    PostAnimCallback__12StateMachineP4Moby(&content->machine, self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(&content->effects, self);
}
