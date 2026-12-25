/* Evaluate__24ApeAnimAdditiveInOutNodef -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the node by the time step, scaled by its speed, and evaluates the
 * add operator with the scaled step.
 */

typedef struct ApeAnimAdditiveInOutNode {
    char pad_00[0x3C];
    float time;                 /* 0x3C */
    float duration;             /* 0x40 */
    float weight;               /* 0x44 */
    float speed;                /* 0x48 */
} ApeAnimAdditiveInOutNode;

extern void Evaluate__22ApeAnimAddOperatorNodef(ApeAnimAdditiveInOutNode *self, float dt);

void Evaluate__24ApeAnimAdditiveInOutNodef(ApeAnimAdditiveInOutNode *self, float dt)
{
    dt *= self->speed;
    self->time += dt;
    Evaluate__22ApeAnimAddOperatorNodef(self, dt);
}
