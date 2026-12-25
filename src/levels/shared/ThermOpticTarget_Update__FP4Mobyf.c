/* ThermOpticTarget_Update__FP4Mobyf -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the target for drawing while the glasses are in use. The
 * result of the append is not used.
 */

typedef struct Moby Moby;

typedef struct MobyArray {
    Moby **items;                           /* 0x00 */
    unsigned short count;                   /* 0x04 */
    unsigned short capacity;                /* 0x06 */
    void *allocator;                        /* 0x08 */
    short itemSize;                         /* 0x0C */
    int flags;                              /* 0x10 */
} MobyArray;

extern MobyArray s_pThermOpticObjectsForRender;
extern int ThermOpticGlasses_IsActive__Fv(void);
extern int Append__t9ApeTArray1ZP4MobyRCP4Moby(MobyArray *self, Moby *const *item);

void ThermOpticTarget_Update__FP4Mobyf(Moby *self, float dt)
{
    if (ThermOpticGlasses_IsActive__Fv())
        Append__t9ApeTArray1ZP4MobyRCP4Moby(&s_pThermOpticObjectsForRender, &self);
}
