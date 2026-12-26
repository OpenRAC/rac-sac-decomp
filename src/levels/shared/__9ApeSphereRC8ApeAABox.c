/* __9ApeSphereRC8ApeAABox -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/frontend/FRONTEND_022FA0.c.
 */

typedef struct ApeSphere ApeSphere;
typedef struct ApeAABox ApeAABox;

extern void Set__9ApeSphereRC8ApeAABox(ApeSphere *self, const ApeAABox *box);

ApeSphere *__9ApeSphereRC8ApeAABox(ApeSphere *self, const ApeAABox *box)
{
    Set__9ApeSphereRC8ApeAABox(self, box);
    return self;
}
