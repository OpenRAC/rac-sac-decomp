/* ShardGunShot_EmitRibbonJoint__FP20RIBBON_Linear2DGroupPC4VEC3T1 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Packs two 3-vectors and a 0.5 end weight into a joint record and emits it
 * on the ribbon group.
 *
 * Adapted from LEVEL_01 pokitaru/LEVEL_01_171C08.c.
 */

typedef struct {
    float v[7];
} RibbonJointRec;

extern void RIBBON_EmitJoint__FP20RIBBON_Linear2DGroupPC20RIBBON_Linear2DPointb(void *group, RibbonJointRec *joint, int flag);

void ShardGunShot_EmitRibbonJoint__FP20RIBBON_Linear2DGroupPC4VEC3T1(void *group, float *a1, float *a2)
{
    RibbonJointRec b;

    b.v[0] = a1[0];
    b.v[1] = a1[1];
    b.v[2] = a1[2];
    b.v[3] = a2[0];
    b.v[4] = a2[1];
    b.v[5] = a2[2];
    b.v[6] = 0.5f;
    RIBBON_EmitJoint__FP20RIBBON_Linear2DGroupPC20RIBBON_Linear2DPointb(group, &b, 0);
}
