/* Navigate_FollowPath__FP8NavigateP4MobyPC14NavigateParamsPC5CurvePUcUi -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Steps the navigator toward its waypoint. On arrival the index moves to the
 * next point of the curve; returns 1 once the last point has been passed.
 */
typedef struct Navigate {
    float pos_00;
    float pos_04;
} Navigate;

typedef struct CurvePoint {
    float x;
    float y;
    float z;
    float w;
} CurvePoint;

typedef struct Curve {
    unsigned char pad_00[4];
    CurvePoint *points_04;
    unsigned char pad_08[0xC];
    unsigned short count_14;
} Curve;

extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *, void *, const void *, unsigned int, float);

static __inline__ void SetTarget(Navigate *self, const CurvePoint *point)
{
    self->pos_00 = point->x;
    self->pos_04 = point->z;
}

int Navigate_FollowPath__FP8NavigateP4MobyPC14NavigateParamsPC5CurvePUcUi(Navigate *self, void *moby, const void *params, const Curve *curve, unsigned char *index, unsigned int flags)
{
    if (Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(self, moby, params, flags | 3, 0.25f) == 0) {
        (*index)++;
        if (*index >= curve->count_14) {
            return 1;
        }
        SetTarget(self, &curve->points_04[*index]);
    }
    return 0;
}
