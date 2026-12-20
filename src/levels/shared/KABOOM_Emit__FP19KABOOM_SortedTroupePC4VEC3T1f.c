/* KABOOM_Emit__FP19KABOOM_SortedTroupePC4VEC3T1f -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a KABOOM particle record at the given position with a random spin
 * and the given velocity and scale.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCS_FIRECRACKER_Emit__FP28GCS_FIRECRACKER_SortedTroupePC4VEC3T1f.c.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Anchor {
    float f_00;
} Anchor;

typedef struct KABOOM_SortedTroupe {
    char pad_00[0x2C];
    Anchor *p_2C;
} KABOOM_SortedTroupe;

typedef struct KabPart {
    char pad_00[4];
    Vec3 pos;
    float f_10;
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
    Vec3 vel;
    float f_30;
} KabPart;

extern int rand(void);
extern KabPart *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, KABOOM_SortedTroupe *o, int n);

void KABOOM_Emit__FP19KABOOM_SortedTroupePC4VEC3T1f(KABOOM_SortedTroupe *self, Vec3 *a, Vec3 *b, float f)
{
    int ok;
    KabPart *e;
    Anchor *p;

    e = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, self, 1);
    if (ok == 0) {
        return;
    }
    p = self->p_2C;
    e->pos = *a;
    e->f_10 = p->f_00;
    e->f_14 = (float)rand() * 4.6566128730773926e-10f;
    e->f_18 = (float)rand() * 4.6566128730773926e-10f;
    e->f_1C = (float)rand() * 4.6566128730773926e-10f;
    e->f_20 = (float)rand() * 4.6566128730773926e-10f;
    e->vel = *b;
    e->f_30 = f;
}
