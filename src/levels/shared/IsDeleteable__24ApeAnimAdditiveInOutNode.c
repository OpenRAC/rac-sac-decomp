/* IsDeleteable__24ApeAnimAdditiveInOutNode -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the node has played for its whole duration.
 */

typedef struct ApeAnimAdditiveInOutNode {
    char pad_00[0x3C];
    float time;                 /* 0x3C */
    float duration;             /* 0x40 */
} ApeAnimAdditiveInOutNode;

int IsDeleteable__24ApeAnimAdditiveInOutNode(ApeAnimAdditiveInOutNode *self)
{
    return self->time >= self->duration;
}
