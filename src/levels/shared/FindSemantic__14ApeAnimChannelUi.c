/* FindSemantic__14ApeAnimChannelUi -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the channel itself, or the one of its children, that has the given semantic.
 */

typedef struct ApeAnimChannel ApeAnimChannel;

struct ApeAnimChannel {
    char pad_00[0x10];
    ApeAnimChannel **children;      /* 0x10 */
    unsigned short childCount;      /* 0x14 */
    char pad_16[0x12];
    unsigned int semantic;          /* 0x28 */
};

ApeAnimChannel *FindSemantic__14ApeAnimChannelUi(ApeAnimChannel *self, unsigned int semantic)
{
    unsigned int i;

    if (self->semantic == semantic) {
        return self;
    }
    for (i = 0; i < self->childCount; i++) {
        ApeAnimChannel *child = self->children[i];

        if (child->semantic == semantic) {
            return child;
        }
    }
    return 0;
}
