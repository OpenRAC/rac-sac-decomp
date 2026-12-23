/* GadgetBotWheel_FixLinks__FP4Moby -- 16 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears two link words of the state record of the object.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_03_178FD0.c.
 */

typedef struct {
    int f00;
    int f04;
    int f08;
    int f0C;
} Rec;

typedef struct {
    char pad00[0x58];
    Rec *rec;
} Obj;

void GadgetBotWheel_FixLinks__FP4Moby(Obj *o)
{
    Rec *r = o->rec;

    r->f04 = 0;
    r->f08 = 0;
}
