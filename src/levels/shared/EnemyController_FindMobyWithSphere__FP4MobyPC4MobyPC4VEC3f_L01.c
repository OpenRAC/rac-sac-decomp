/* EnemyController_FindMobyWithSphere__FP4MobyPC4MobyPC4VEC3f -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Scans the object's twelve records for the first linked moby (other than
 * the skipped one) whose collision accepts the sphere, and returns it.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_16EF10.c.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct EnemyProf {
    unsigned char count;        /* 0x00 */
    char pad01[3];
    void *prims;                /* 0x04 */
} EnemyProf;

typedef struct EnemySlot {      /* stride 0x34 */
    char pad00[0x10];
    EnemyProf *prof;            /* 0x10 */
    int w14;                    /* 0x14 */
    char pad18[0x34 - 0x18];
} EnemySlot;

typedef struct EnemyInfo {
    char pad00[4];
    EnemySlot *slots;           /* 0x04 */
} EnemyInfo;

typedef struct EnemyMoby {
    char pad00[0x40];
    EnemyInfo *info;            /* 0x40 */
    unsigned char slotIndex;    /* 0x44 */
} EnemyMoby;

typedef struct EnemyRec {       /* stride 0x20 */
    EnemyMoby *e;               /* 0x00 */
    char pad04[0x1C];
} EnemyRec;

typedef struct EnemyCtl {
    char pad00[0x58];
    EnemyRec *recs;             /* 0x58 */
} EnemyCtl;

extern int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(const VEC3 *pos, float radius, void *prims, int count, EnemyMoby *m);
extern int COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(const VEC3 *pos, float radius, int mesh, EnemyMoby *m);

EnemyMoby *EnemyController_FindMobyWithSphere__FP4MobyPC4MobyPC4VEC3f(EnemyCtl *self, EnemyMoby *skip, const VEC3 *pos, float radius)
{
    int i;
    EnemyMoby *e;
    EnemySlot *s;
    EnemyRec *r;

    for (i = 0; i < 12; i++) {
        r = self->recs + i;
        e = r->e;
        if (e == 0 || e == skip) {
            continue;
        }
        s = e->info->slots + e->slotIndex;
        if (s->prof != 0) {
            if ((unsigned char)MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(pos, radius, s->prof->prims, s->prof->count, e) != 0) {
                return e;
            }
        } else {
            if ((unsigned char)COL_TestSphereWithMesh__FPC4VEC3fPC13CollisionMeshPC7MATRIX4(pos, radius, s->w14, e) != 0) {
                return e;
            }
        }
    }
    return 0;
}
