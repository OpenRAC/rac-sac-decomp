/* QwarkBlaster_TypeInit__FP8MobyType -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the two laser bolt troupes that all of Qwark's blasters share and
 * selects the first one.
 */

struct Moby;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;                     /* 0x0C */
} MobyType;

typedef struct LASERBOLTQWARK_Config { int words[60]; } LASERBOLTQWARK_Config;
typedef struct LASERBOLTQWARK_Troupe { char pad_00[0x50]; } LASERBOLTQWARK_Troupe;

extern unsigned char D_L11_0028557C;
extern LASERBOLTQWARK_Config D_L11_003CA9D0;
extern LASERBOLTQWARK_Config D_L11_003CAAC0;
extern LASERBOLTQWARK_Troupe D_L11_003CD5B8;
extern LASERBOLTQWARK_Troupe D_L11_003CD608;

extern void LASERBOLTQWARK_ConfigRefresh__FP21LASERBOLTQWARK_Config(LASERBOLTQWARK_Config *config);
extern void LASERBOLTQWARK_TroupeCreate__FP21LASERBOLTQWARK_Troupe17WEAPSTAT_DamageIDPC21LASERBOLTQWARK_ConfigP4MobyPC16AudioEventParams(
    LASERBOLTQWARK_Troupe *troupe, int damage, const LASERBOLTQWARK_Config *config, struct Moby *mobys, const void *audio);

void QwarkBlaster_TypeInit__FP8MobyType(MobyType *self)
{
    LASERBOLTQWARK_ConfigRefresh__FP21LASERBOLTQWARK_Config(&D_L11_003CA9D0);
    LASERBOLTQWARK_TroupeCreate__FP21LASERBOLTQWARK_Troupe17WEAPSTAT_DamageIDPC21LASERBOLTQWARK_ConfigP4MobyPC16AudioEventParams(
        &D_L11_003CD5B8, 0xD8, &D_L11_003CA9D0, self->mobys, 0);
    LASERBOLTQWARK_ConfigRefresh__FP21LASERBOLTQWARK_Config(&D_L11_003CAAC0);
    LASERBOLTQWARK_TroupeCreate__FP21LASERBOLTQWARK_Troupe17WEAPSTAT_DamageIDPC21LASERBOLTQWARK_ConfigP4MobyPC16AudioEventParams(
        &D_L11_003CD608, 0xD9, &D_L11_003CAAC0, self->mobys, 0);
    D_L11_0028557C = 0;
}
