/* NAVMESH_SetTargetPos__FP8NavigatePC4VEC3b -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the point a navigator walks to: either moved to a valid place of its mesh, or taken as
 * it is with the mesh cell it lies in looked up.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct NavMesh {
    char pad_00[0x14];
} NavMesh;

typedef struct NavAgent {
    unsigned char mesh;             /* 0x00 */
    char pad_01;
    unsigned char targetCell;       /* 0x02 */
} NavAgent;

typedef struct Navigate {
    float targetX;                  /* 0x00 */
    float targetZ;                  /* 0x04 */
    char pad_08[0x24];
    NavAgent *agent;                /* 0x2C */
} Navigate;

extern NavMesh *D_L01_0031C588;
extern int NAVMESH_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *nav, VEC4 *pos,
                                                        unsigned char *moved, unsigned int tries);
extern int func_L01_041898(NavMesh *mesh, const VEC3 *pos, int cell, int flag);

int NAVMESH_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *self, const VEC3 *pos, int makeValid)
{
    NavAgent *agent = self->agent;
    NavMesh *mesh = &D_L01_0031C588[agent->mesh];
    VEC3 target;

    target.x = pos->x;
    target.y = pos->y;
    target.z = pos->z;
    if (makeValid) {
        VEC4 valid;

        valid.x = target.x;
        valid.y = target.y;
        valid.z = target.z;
        valid.w = 1.0f;
        NAVMESH_MakeValidPos__FPC8NavigateP4VEC4PbUi(self, &valid, 0, 8);
        self->targetX = valid.x;
        self->targetZ = valid.z;
    } else {
        agent->targetCell = func_L01_041898(mesh, &target, agent->targetCell, 0);
        self->targetX = target.x;
        self->targetZ = target.z;
    }
    return 1;
}
