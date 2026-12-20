/* GCSPICKUPMODEL_Emit__FP21GCSPICKUPMODEL_TroupePC4VEC3 -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one effect record at a position, seeded from the shared frame
 * template and the troupe's parameters, then starts its two sub-objects.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_128718.c.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 a;
    Vec3 b;
    Vec3 c;
} Frame;

typedef struct {
    int w_00;
    float f_04;
    Vec3 pos;
    Vec3 vec;
    Frame frame;
    Vec3 pos2;
    char part50[0x24];
    char part74[4];
} Rec;

typedef struct {
    char pad_00[4];
    float f_04;
    float f_08;
    int idx;
} Params;

typedef struct {
    char pad_00[0x34];
    Params *params;
} Troupe;

extern Frame D_L24_003A3078;
extern Vec3 D_L24_0025C7A8;
extern char D_L24_0035EC10[];

extern Rec *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, Troupe *o, int n);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(Vec3 *out, Frame *m, Vec3 *v);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(char *m, Vec3 *axis, float angle);
extern void FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(char *cluster, char *config, int n);

void GCSPICKUPMODEL_Emit__FP21GCSPICKUPMODEL_TroupePC4VEC3(Troupe *self, Vec3 *pos)
{
    int ok;
    Rec *r;
    Params *p;
    Vec3 *vp;

    p = self->params;
    r = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, self, 1);
    if (ok == 0) {
        return;
    }
    vp = &r->vec;
    r->w_00 = 0;
    r->f_04 = p->f_08;
    r->frame = D_L24_003A3078;
    r->pos2 = *pos;
    r->pos = *pos;
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(vp, &D_L24_003A3078, &D_L24_0025C7A8);
    vp->x = vp->x + pos->x;
    vp->y = vp->y + pos->y;
    vp->z = vp->z + pos->z;
    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(r->part50, &D_L24_003A3078.b, p->f_04);
    FLARE_Reset__FP13FLARE_ClusterPC19FLARE_ClusterConfigi(r->part74, D_L24_0035EC10 + p->idx * 0xA0, 2);
}
