/* Update__13ArenaBehaviorf -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the animation speed of the object the behaviour belongs to and moves it along
 * with the object it is attached to.
 *
 * The playback and the attachment are members of the machine, yet their addresses
 * are tested against null; the retail code does the same.
 */

typedef struct MATRIX4 MATRIX4;

typedef struct MATRIX43 {
    float m[4][3];
} MATRIX43;

typedef struct AnimPlayback {
    char unk_00;
    unsigned char paused;           /* 0x01 */
    char pad_02[2];
    float speed;                    /* 0x04 */
    char pad_08[4];
    float scale;                    /* 0x0C */
} AnimPlayback;

typedef struct AnimState {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimState;

typedef struct Moby {
    char pad_00[0x48];
    AnimState *anim;                /* 0x48 */
} Moby;

typedef struct Attachment {
    MATRIX4 *parent;                /* 0x00 */
    MATRIX43 parentMatrix;          /* 0x04 */
    MATRIX43 offset;                /* 0x34 */
} Attachment;

typedef struct ArenaStateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    AnimPlayback playback;          /* 0x14 */
    char pad_24[4];
    Attachment attachment;          /* 0x28 */
} ArenaStateMachine;

typedef struct ArenaBehavior {
    int unk_00;
    ArenaStateMachine *machine;     /* 0x04 */
    const void *vtbl;               /* 0x08 */
    unsigned char active;           /* 0x0C */
} ArenaBehavior;

extern void MatrixMul__FP7MATRIX4PC8MATRIX43PC7MATRIX4(MATRIX4 *out, const MATRIX43 *a, const MATRIX4 *b);
extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX4 *in);

void Update__13ArenaBehaviorf(ArenaBehavior *self, float dt)
{
    ArenaStateMachine *machine = self->machine;
    Moby *moby = machine->moby;
    AnimPlayback *playback = &machine->playback;
    Attachment *attachment = &machine->attachment;

    if (playback != 0) {
        playback->paused = self->active ^ 1;
        moby->anim->speed = playback->speed * playback->scale;
    } else {
        moby->anim->speed = 1.0f;
    }
    if (attachment != 0 && attachment->parent != 0) {
        MatrixMul__FP7MATRIX4PC8MATRIX43PC7MATRIX4((MATRIX4 *)moby, &attachment->offset, attachment->parent);
        VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&attachment->parentMatrix, attachment->parent);
    }
}
