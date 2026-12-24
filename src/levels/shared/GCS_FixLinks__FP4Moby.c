/* GCS_FixLinks__FP4Moby -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initialises the curve links of the moby, clearing each link word that
 * fails to initialise, then fixes the world links.
 */

struct CurveLink;

typedef struct GCSMoby {
    char pad_00[0x54];
    int *field_54;                  /* 0x54 */
} GCSMoby;

extern int MOBY_InitCurveLink__FP9CurveLink(struct CurveLink *link);
extern void GCSWORLD_FixLinks__Fv(void);

void GCS_FixLinks__FP4Moby(GCSMoby *object)
{
    int *link;
    int i;

    link = object->field_54;
    for (i = 0; i < 1; i++) {
        if (MOBY_InitCurveLink__FP9CurveLink((struct CurveLink *)link) == 0) {
            *link = 0;
        }
        link++;
    }
    GCSWORLD_FixLinks__Fv();
}
