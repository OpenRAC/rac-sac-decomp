/* GetNodeNameHash__C15ApeAnimTreeNode -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hashes the name of an animation tree node, which the node's name
 * provider returns from an adjusted pointer into the node.
 *
 * Written from the retail listing; the suggested start source
 * src/levels/shared/Create__14ApeLightSetMgr.c was not close enough to adapt.
 */

struct ApeNameProvider {
    char pad_00[0x18];
    short delta;                        /* 0x18 */
    char pad_1A[2];
    char *(*getName)(void *);           /* 0x1C */
};

struct ApeAnimTreeNode {
    char pad_00[0x24];
    struct ApeNameProvider *provider;   /* 0x24 */
};

extern unsigned int GenerateHash32__7ApeHashPCc(char *);

unsigned int GetNodeNameHash__C15ApeAnimTreeNode(const struct ApeAnimTreeNode *self)
{
    struct ApeNameProvider *p = self->provider;
    return GenerateHash32__7ApeHashPCc(p->getName((char *)self + p->delta));
}
