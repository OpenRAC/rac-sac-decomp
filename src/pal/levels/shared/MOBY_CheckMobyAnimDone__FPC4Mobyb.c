/* MOBY_CheckMobyAnimDone__FPC4Mobyb -- 248 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Tells whether the current animation of the moby is done, for a looping one on request
 * whether it ends within the next frame.
 */

typedef struct Anim {
    char pad_00[8];
    float duration;             /* 0x08 */
} Anim;

typedef struct NodeVtbl {
    char pad_00[0x68];
    short doneDelta;            /* 0x68 */
    short doneIndex;
    int (*isDone)(void *self);  /* 0x6C */
} NodeVtbl;

typedef struct NodeBase {
    char pad_00[0x24];
    NodeVtbl *vtbl;             /* 0x24 */
} NodeBase;

typedef struct AnimNode {
    int unk_00;                 /* 0x00 */
    NodeBase base;              /* 0x04 */
    char pad_2C[0xC];
    float time;                 /* 0x38 */
    int endState;               /* 0x3C */
    Anim *anim;                 /* 0x40 */
} AnimNode;

typedef struct AnimSet {
    char pad_00[0x10];
    float speed;                /* 0x10 */
    char pad_14[0xA8];
    AnimNode *node;             /* 0xBC */
} AnimSet;

typedef struct Moby {
    char pad_00[0x48];
    AnimSet *animSet;           /* 0x48 */
} Moby;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *self);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *self, unsigned int anim);

static __inline__ int IsDone(AnimNode *node)
{
    NodeVtbl *vtbl = node->base.vtbl;
    char *base = (char *)&node->base;

    return vtbl->isDone(base + vtbl->doneDelta);
}

int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *self, int checkLoop)
{
    if (self->animSet != 0 && self->animSet->node != 0) {

        if (checkLoop && self->animSet->node->endState == 1) {
            float time = self->animSet->node->time;
            float duration = self->animSet->node->anim->duration;
            float end;

            while (time > duration) {
                time -= duration;
            }
            end = time + self->animSet->speed * (1.0f / 25.0f);
            return end > MOBY_GetMobyAnimDuration__FPC4MobyUi(self, MOBY_GetMobyAnim__FPC4Moby(self));
        }
        return IsDone(self->animSet->node);
    }
    return 1;
}
