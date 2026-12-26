/* QwarkBlaster_CreateProjectile__FPC4VEC3T0 -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one laser bolt of Qwark's blaster, from the second troupe while rapid
 * fire is enabled and from the first one otherwise.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct LASERBOLTQWARK_Troupe { char pad_00[0x50]; } LASERBOLTQWARK_Troupe;

extern unsigned char D_L11_0028557C;
extern LASERBOLTQWARK_Troupe D_L11_003CD5B8;
extern LASERBOLTQWARK_Troupe D_L11_003CD608;

extern void LASERBOLTQWARK_Emit__FP21LASERBOLTQWARK_TroupePC4VEC3T1Ui(LASERBOLTQWARK_Troupe *troupe, const VEC3 *pos, const VEC3 *dir, unsigned int flags);

void QwarkBlaster_CreateProjectile__FPC4VEC3T0(const VEC3 *pos, const VEC3 *dir)
{
    if (D_L11_0028557C) {
        LASERBOLTQWARK_Emit__FP21LASERBOLTQWARK_TroupePC4VEC3T1Ui(&D_L11_003CD608, pos, dir, 0);
    } else {
        LASERBOLTQWARK_Emit__FP21LASERBOLTQWARK_TroupePC4VEC3T1Ui(&D_L11_003CD5B8, pos, dir, 0);
    }
}
