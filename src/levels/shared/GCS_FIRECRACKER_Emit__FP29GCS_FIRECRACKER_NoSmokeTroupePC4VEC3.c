/* GCS_FIRECRACKER_Emit__FP29GCS_FIRECRACKER_NoSmokeTroupePC4VEC3 -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a firecracker particle record with a random spin and a matching marker record at the same spot.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_114A88.c.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Anchor {
    float f_00;
    char pad_04[0xCC];
    int w_D0;
} Anchor;

typedef struct GCS_FIRECRACKER_NoSmokeTroupe {
    char pad_00[0x28];
    int w_28;
    Anchor *p_2C;
} GCS_FIRECRACKER_NoSmokeTroupe;

typedef struct Part {
    char pad_00[4];
    Vec3 pos;
    float f_10;
    float f_14;
    float f_18;
    float f_1C;
} Part;

typedef struct Mark {
    float f_00;
    Vec3 pos;
    int *p_10;
} Mark;

extern int rand(void);
extern Part *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, GCS_FIRECRACKER_NoSmokeTroupe *o, int n);
extern Mark *PAR_Emit__FPiii(int *ok, int w, int n);

void GCS_FIRECRACKER_Emit__FP29GCS_FIRECRACKER_NoSmokeTroupePC4VEC3(GCS_FIRECRACKER_NoSmokeTroupe *self, Vec3 *a)
{
    int ok1;
    int ok2;
    Part *e;
    Mark *m;
    Anchor *p;
    int *q;

    e = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok1, self, 1);
    if (ok1 == 0) {
        return;
    }
    p = self->p_2C;
    q = &p->w_D0;
    e->pos = *a;
    e->f_10 = p->f_00;
    e->f_14 = (float)rand() * 4.6566128730773926e-10f;
    e->f_18 = (float)rand() * 4.6566128730773926e-10f;
    e->f_1C = (float)rand() * 4.6566128730773926e-10f;
    m = PAR_Emit__FPiii(&ok2, self->w_28, 1);
    if (ok2 != 0) {
        m->f_00 = 1.0f;
        m->pos = *a;
        m->p_10 = q;
    }
}
