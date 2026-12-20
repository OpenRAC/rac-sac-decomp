/* FIRECRACKER_Emit__FP24FIRECRACKER_SortedTroupePC4VEC3T1f -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a randomized firecracker particle at a position with a given velocity and, when the troupe has a linked slot, a second marker record at the same spot.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0EF960.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[4];
    Vec3 pos;
    float f_10;
    float f_14;
    float f_18;
    float f_1C;
    Vec3 vel;
    float f_2C;
} Rec;

typedef struct {
    float f_00;
    Vec3 pos;
    char *link;
} Mark;

typedef struct {
    float f_00;
} Params;

typedef struct {
    char pad_00[0x28];
    int link;
    Params *params;
} FIRECRACKER_SortedTroupe;

extern Rec *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, FIRECRACKER_SortedTroupe *o, int n);
extern Mark *PAR_Emit__FPiii(int *ok, int link, int n);
extern int rand(void);

void FIRECRACKER_Emit__FP24FIRECRACKER_SortedTroupePC4VEC3T1f(FIRECRACKER_SortedTroupe *self, Vec3 *pos, Vec3 *vel, float f)
{
    int ok;
    int ok2;
    Rec *r;
    Mark *m;
    Params *p;
    char *link;

    r = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, self, 1);
    if (ok == 0) {
        return;
    }
    p = self->params;
    r->pos = *pos;
    r->f_10 = p->f_00;
    r->f_14 = (float)rand() * 4.6566128730773926e-10f;
    r->f_18 = (float)rand() * 4.6566128730773926e-10f;
    r->f_1C = (float)rand() * 4.6566128730773926e-10f;
    r->vel = *vel;
    r->f_2C = f;
    if (self->link != -1) {
        link = (char *)p + 0xD4;
        m = PAR_Emit__FPiii(&ok2, self->link, 1);
        if (ok2 != 0) {
            m->f_00 = 1.0f;
            m->pos = *pos;
            m->link = link;
        }
    }
}
