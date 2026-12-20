/* Navigate_FollowPath__FP8NavigateP4MobyPC14NavigateParamsPC5CurvePUcUi -- 148 bytes. LEVEL1.REL 0x008C78 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x33; 2 of 37 words differ.
 * The compiled code uses an ordinary branch on the step result, while
 * retail uses a branch-likely. Retail also loads the constant 1 into the
 * result register in the delay slot of the cursor bounds test, whereas the
 * attempt always yields 0 there, so the attempt's source also returns the
 * wrong value on the past-the-end path.
 *
 * Steps the navigator toward its waypoint; on arrival it advances the byte
 * cursor and copies the next waypoint's x and z into the navigation
 * position.
 *
 * Reopen with the sibling variant's shape: nest the cursor advance inside
 * the arrival test and return 1 when the cursor is not below the waypoint
 * count, returning 0 otherwise, which would explain both the likely branch
 * and the loaded 1.
 */
typedef struct Navigate {
    float pos_00;
    float pos_04;
} Navigate;

typedef struct Ent031C28 {
    float x;
    float y;
    float z;
    float w;
} Ent031C28;

typedef struct Curve {
    unsigned char pad_00[4];
    Ent031C28 *recs_04;
    unsigned char pad_08[0xC];
    unsigned short count_14;
} Curve;

extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *, void *, const void *, unsigned int, float);

int Navigate_FollowPath__FP8NavigateP4MobyPC14NavigateParamsPC5CurvePUcUi(Navigate *self, void *moby, const void *params, const Curve *curve, unsigned char *cnt, unsigned int flags)
{
    Ent031C28 *e;

    if (Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(self, moby, params, flags | 3, 0.25f) != 0) {
        return 0;
    }
    (*cnt)++;
    if (*cnt < curve->count_14) {
        e = (Ent031C28 *)(*cnt * sizeof(Ent031C28) + (unsigned int)curve->recs_04);
        self->pos_00 = e->x;
        self->pos_04 = e->z;
    }
    return 0;
}
