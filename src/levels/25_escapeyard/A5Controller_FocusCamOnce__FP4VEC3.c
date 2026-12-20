/* A5Controller_FocusCamOnce__FP4VEC3 -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Points the escape-yard camera at a position the first time it is called.
 */
typedef struct VEC3 { float x, y, z; } VEC3;

extern void A5Controller_FocusCam__FP4VEC3(VEC3 *pos);
extern unsigned char D_L25_0029978C;

void A5Controller_FocusCamOnce__FP4VEC3(VEC3 *pos)
{
    if (D_L25_0029978C == 0) {
        A5Controller_FocusCam__FP4VEC3(pos);
        D_L25_0029978C = 1;
    }
}
