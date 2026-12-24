/* FADEOVERLAY_IsIdle__Fv -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the question to the global fade overlay object, calling
 * FADEOVERLAYOBJ_IsIdle.
 * Returns its answer.
 */

typedef struct tFADEOVERLAY tFADEOVERLAY;

extern tFADEOVERLAY D_FE_00144C40;

extern int FADEOVERLAYOBJ_IsIdle__FP12tFADEOVERLAY(tFADEOVERLAY *self);

int FADEOVERLAY_IsIdle__Fv(void)
{
    return FADEOVERLAYOBJ_IsIdle__FP12tFADEOVERLAY(&D_FE_00144C40);
}
