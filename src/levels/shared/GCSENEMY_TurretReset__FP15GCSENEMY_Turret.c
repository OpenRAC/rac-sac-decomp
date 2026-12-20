/* GCSENEMY_TurretReset__FP15GCSENEMY_Turret -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets a turret sub-object to its idle state: clears the timers and
 * counters, sets the active flag and parks the two float fields at 1e30.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0FE808.c.
 */

typedef struct GCSENEMY_Turret {
    int f00;
    int f04;
    int f08;
    int x0C;
    int y10;
    int z14;
    float f18;
    float f1C;
    int f20;
    int f24;
    int f28;
    unsigned char b2C;
    unsigned char b2D;
} GCSENEMY_Turret;

static __inline__ void ClearTriple(int *v)
{
    v[2] = 0;
    v[0] = 0;
    v[1] = 0;
}

void GCSENEMY_TurretReset__FP15GCSENEMY_Turret(GCSENEMY_Turret *self)
{
    self->b2D = 0;
    self->b2C = 1;
    self->f18 = 1.0e30f;
    self->f1C = 1.0e30f;
    self->f20 = 0;
    self->f24 = 0;
    self->f28 = 0;
    self->f08 = 0;
    self->f00 = 0;
    self->f04 = 0;
    ClearTriple(&self->x0C);
}
