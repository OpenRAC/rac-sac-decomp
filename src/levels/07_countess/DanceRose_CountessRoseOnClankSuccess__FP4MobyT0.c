/* DanceRose_CountessRoseOnClankSuccess__FP4MobyT0 -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the bone world matrix of the object's bone 0x2C into a local matrix
 * and copies all sixteen elements into the second object's matrix.
 */

extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(char *moby, float *mtx, unsigned int bone, int flag, int t);

void DanceRose_CountessRoseOnClankSuccess__FP4MobyT0(char *moby, char *target_moby)
{
    float mtx[16];
    float *d = (float *)target_moby;

    MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(moby, mtx, 0x2C, 1, 0);
    d[8] = mtx[8];
    d[9] = mtx[9];
    d[10] = mtx[10];
    d[11] = mtx[11];
    d[0] = mtx[0];
    d[1] = mtx[1];
    d[2] = mtx[2];
    d[3] = mtx[3];
    d[4] = mtx[4];
    d[5] = mtx[5];
    d[6] = mtx[6];
    d[7] = mtx[7];
    d[12] = mtx[12];
    d[13] = mtx[13];
    d[14] = mtx[14];
    d[15] = mtx[15];
}
