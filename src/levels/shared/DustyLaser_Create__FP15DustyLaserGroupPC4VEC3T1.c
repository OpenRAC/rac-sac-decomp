/* DustyLaser_Create__FP15DustyLaserGroupPC4VEC3T1 -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one laser beam into the group; the beam follows the two given points.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

struct DustyLaserGroup;

typedef struct DustyLaser {
    float unk_00;               /* 0x00 */
    const VEC3 *start;          /* 0x04 */
    const VEC3 *end;            /* 0x08 */
    float unk_0C;               /* 0x0C */
} DustyLaser;

extern DustyLaser *PAR_Emit__FPiP9PAR_Groupi(int *count, struct DustyLaserGroup *group, int wanted);

void DustyLaser_Create__FP15DustyLaserGroupPC4VEC3T1(struct DustyLaserGroup *group, const VEC3 *start,
                                                     const VEC3 *end)
{
    int count = 1;
    DustyLaser *laser = PAR_Emit__FPiP9PAR_Groupi(&count, group, 1);

    if (count == 1) {
        laser->unk_00 = 0.0f;
        laser->start = start;
        laser->end = end;
        laser->unk_0C = 0.0f;
    }
}
