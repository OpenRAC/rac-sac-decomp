/* AddJoint__13ApeAnimIKNodeUiUi -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards to a virtual method of the node's instance, when it has one.
 */

struct VtblEntry {
    short delta;                /* 0x0 */
    short index;                /* 0x2 */
    int (*func)(void *);        /* 0x4 */
};

typedef struct ApeInstance {
    char pad_00[0xC];
    struct VtblEntry *vtbl;     /* 0x0C */
} ApeInstance;

typedef struct ApeAnimIKNode {
    char pad_00[0x68];
    ApeInstance *instance;      /* 0x68 */
} ApeAnimIKNode;

void AddJoint__13ApeAnimIKNodeUiUi(ApeAnimIKNode *self, unsigned int joint, unsigned int parent)
{
    ApeInstance *inst = self->instance;

    if (inst) {
        inst->vtbl[7].func((char *)inst + inst->vtbl[7].delta);
    }
}
