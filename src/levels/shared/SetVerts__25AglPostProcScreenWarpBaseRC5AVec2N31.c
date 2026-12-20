/* SetVerts__25AglPostProcScreenWarpBaseRC5AVec2N31 -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the four 2D corner vectors passed in into the screen-warp record,
 * two floats each, in argument order.
 *
 * Adapted from rac5-sm-decomp src/levels/02_ryllus/LEVEL_02_129E78.c.
 */
typedef struct AVec2 {
    float x;
    float y;
} AVec2;

typedef struct AglPostProcScreenWarpBase {
    char pad_0000[0x1670];
    AVec2 verts[4];          /* 0x1670, stride 8 */
} AglPostProcScreenWarpBase;

void SetVerts__25AglPostProcScreenWarpBaseRC5AVec2N31(AglPostProcScreenWarpBase *self,
                                                      const AVec2 *v0, const AVec2 *v1,
                                                      const AVec2 *v2, const AVec2 *v3)
{
    self->verts[0].x = v0->x;
    self->verts[0].y = v0->y;
    self->verts[1].x = v1->x;
    self->verts[1].y = v1->y;
    self->verts[2].x = v2->x;
    self->verts[2].y = v2->y;
    self->verts[3].x = v3->x;
    self->verts[3].y = v3->y;
}
