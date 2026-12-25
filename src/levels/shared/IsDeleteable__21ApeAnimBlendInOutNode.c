/* IsDeleteable__21ApeAnimBlendInOutNode -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the blend is marked as finished or has played to its end.
 */

typedef struct ApeAnimBlendInOutNode {
    char pad_00[0x48];
    float time;                 /* 0x48 */
    float duration;             /* 0x4C */
    unsigned char finished;     /* 0x50 */
} ApeAnimBlendInOutNode;

int IsDeleteable__21ApeAnimBlendInOutNode(ApeAnimBlendInOutNode *self)
{
    if (self->finished)
        return 1;
    return self->time >= self->duration;
}
