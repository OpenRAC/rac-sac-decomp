/* sceVu0CameraMatrix -- 176 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the world-to-camera matrix from the camera position, the view
 * direction and the up vector.
 */

typedef float Vector[4] __attribute__((aligned(16)));

extern void sceVu0UnitMatrix(Vector *m);
extern void sceVu0OuterProduct(float *out, float *a, float *b);
extern void sceVu0Normalize(float *out, float *in);
extern void sceVu0TransMatrix(Vector *out, Vector *in, float *offset);
extern void sceVu0InversMatrix(Vector *out, Vector *in);

void sceVu0CameraMatrix(Vector *m, float *position, float *forward, float *up)
{
    Vector basis[4];
    Vector side;

    sceVu0UnitMatrix(basis);
    sceVu0OuterProduct(side, up, forward);
    sceVu0Normalize(basis[0], side);
    sceVu0Normalize(basis[2], forward);
    sceVu0OuterProduct(basis[1], basis[2], basis[0]);
    sceVu0TransMatrix(basis, basis, position);
    sceVu0InversMatrix(m, basis);
}
