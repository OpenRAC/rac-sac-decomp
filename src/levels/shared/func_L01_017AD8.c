/* func_L01_017AD8 -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the fly camera and returns its matrix.
 */

typedef struct MATRIX4 MATRIX4;

extern MATRIX4 g_flyCamMat;
extern void func_L01_017440(void);

const MATRIX4 *func_L01_017AD8(void)
{
    func_L01_017440();
    return &g_flyCamMat;
}
