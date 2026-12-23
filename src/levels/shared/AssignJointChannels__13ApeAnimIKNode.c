/* AssignJointChannels__13ApeAnimIKNode -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands the node to every one of its joints, which take their channels from it.
 */

typedef struct ApeAnimIKNode ApeAnimIKNode;
typedef struct ApeIKJoint ApeIKJoint;

typedef struct ApeIKJointVtable {
    char pad_00[0x20];
    short assignDelta;              /* 0x20 */
    short assignIndex;              /* 0x22 */
    void (*assign)(void *self, ApeAnimIKNode *node);    /* 0x24 */
} ApeIKJointVtable;

struct ApeIKJoint {
    char pad_00[0x30];
    const ApeIKJointVtable *vtable; /* 0x30 */
};

typedef struct ApeIKJointArray {
    ApeIKJoint **items;             /* 0x00 */
    unsigned short count;           /* 0x04 */
} ApeIKJointArray;

struct ApeAnimIKNode {
    char pad_00[0x40];
    ApeIKJointArray joints;         /* 0x40 */
};

static __inline__ int Count(const ApeIKJointArray *self)
{
    return self->count;
}

static __inline__ ApeIKJoint **At(ApeIKJointArray *self, int i)
{
    return &self->items[i];
}

void AssignJointChannels__13ApeAnimIKNode(ApeAnimIKNode *self)
{
    int i;

    for (i = 0; i < Count(&self->joints); i++) {
        ApeIKJoint *joint = *At(&self->joints, i);

        joint->vtable->assign((char *)joint + joint->vtable->assignDelta, self);
    }
}
