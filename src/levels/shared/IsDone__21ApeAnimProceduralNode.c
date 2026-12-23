/* IsDone__21ApeAnimProceduralNode -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the elapsed time has reached the total duration; a node
 * without a duration never ends.
 */

typedef struct ApeAnimProceduralNode {
    char pad_00[0x2C];
    float time;                 /* 0x2C */
    float duration;             /* 0x30 */
} ApeAnimProceduralNode;

int IsDone__21ApeAnimProceduralNode(ApeAnimProceduralNode *self)
{
    if (self->duration == 0.0f)
        return 0;
    return self->time >= self->duration;
}
