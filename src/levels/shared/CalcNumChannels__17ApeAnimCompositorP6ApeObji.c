/* CalcNumChannels__17ApeAnimCompositorP6ApeObji -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the animation channels of an object tree: each child in the
 * object's child list is counted recursively onto the running count, and
 * the object itself adds one.
 */

typedef struct ApeAnimCompositor ApeAnimCompositor;
typedef struct ApeObj ApeObj;

struct ApeObj
{
    char pad_00[0xF8];
    ApeObj *next_F8;     /* 0xF8: next sibling */
    ApeObj *first_FC;    /* 0xFC: first child */
};

int CalcNumChannels__17ApeAnimCompositorP6ApeObji(ApeAnimCompositor *self, ApeObj *obj, int count)
{
    ApeObj *child;

    child = obj->first_FC;
    while (child != 0) {
        count = CalcNumChannels__17ApeAnimCompositorP6ApeObji(self, child, count);
        child = child->next_F8;
    }
    return count + 1;
}
