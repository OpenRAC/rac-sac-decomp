/* Arena5Guard_Term__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Unlinks the list node embedded in the guard's state from its neighbours,
 * clears its back link, then runs the camera fader init.
 *
 * Adapted from rac5-sm-decomp src/levels/02_ryllus/LEVEL_02_163130.c.
 */

typedef struct Node {
    struct Node *next_00;
    char pad_04[0x10];
    struct Node *back_14;
} Node;

typedef struct {
    char pad_00[8];
    Node node_08;
} State;

typedef struct Moby {
    char pad_00[0x58];
    State *state_58;
} Moby;

extern void CameraFader_Init__FP4Moby(Moby *self);

static __inline__ void unlinkNode(Node *n)
{
    if (n->back_14 != 0) {
        n->back_14->next_00 = n->next_00;
        if (n->next_00 != 0) {
            n->next_00->back_14 = n->back_14;
        }
        n->back_14 = 0;
    }
}

void Arena5Guard_Term__FP4Moby(Moby *self)
{
    State *st = self->state_58;

    unlinkNode(&st->node_08);
    CameraFader_Init__FP4Moby(self);
}
