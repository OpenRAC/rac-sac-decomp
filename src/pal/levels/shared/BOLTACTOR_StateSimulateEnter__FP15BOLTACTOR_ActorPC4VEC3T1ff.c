/* BOLTACTOR_StateSimulateEnter__FP15BOLTACTOR_ActorPC4VEC3T1ff -- 80 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Clears the state halfword, resets the bolt body with two fixed tables
 * and the two vector arguments, and sets a delay of 50 frames.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_151C20.c.
 */

typedef struct {
    char pad_00[0x14];
    short w_14;             /* 0x14 */
    char pad_16[0x60 - 0x16];
    char body_60[0x98 - 0x60]; /* 0x60: BALLPHYSICS body */
    float f_98;             /* 0x98 */
} Actor;

extern char D_L01_003AADBC[];
extern char D_L01_0026B288[];

void BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(void *a0, void *a1, void *a2, void *a3, void *t0, float f1, float f2);

void BOLTACTOR_StateSimulateEnter__FP15BOLTACTOR_ActorPC4VEC3T1ff(Actor *self, void *a1, void *a2, float f1, float f2)
{
    self->w_14 = 0;
    BALLPHYSICS_BodyReset__FP16BALLPHYSICS_BodyP22BALLPHYSICS_DispatcherPC18BALLPHYSICS_ConfigPC4VEC3T3ff(self->body_60, D_L01_003AADBC, D_L01_0026B288, a1, a2, f1, f2);
    self->f_98 = 50.0f;
}
