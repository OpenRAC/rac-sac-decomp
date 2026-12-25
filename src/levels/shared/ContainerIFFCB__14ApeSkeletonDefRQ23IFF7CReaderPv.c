/* ContainerIFFCB__14ApeSkeletonDefRQ23IFF7CReaderPv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the skeleton chunk of a geometry definition: the sub-chunks create
 * the skeleton definition, which the geometry then references. The reference
 * that the assignment returns is dropped.
 */

struct CReader;
struct ApeSkeletonDef;

typedef struct ApeGeomDef {
    char pad_00[0x9C];
    struct ApeSkeletonDef *skeleton;    /* 0x9C */
} ApeGeomDef;

extern void Process__Q23IFF7CReaderPv(struct CReader *reader, void *object);
extern ApeGeomDef *ApeBaseObjCast__H1Z10ApeGeomDef_Pv15ApeEBaseObjType_PX01(void *object, int type);
extern struct ApeSkeletonDef **__as__t10ApeTRefPtr1Z14ApeSkeletonDefP14ApeSkeletonDef(
    struct ApeSkeletonDef **reference, struct ApeSkeletonDef *skeleton);
extern void Release__14ApeSkeletonDef(struct ApeSkeletonDef *self);

int ContainerIFFCB__14ApeSkeletonDefRQ23IFF7CReaderPv(struct CReader *reader, void *object)
{
    struct ApeSkeletonDef *skeleton = 0;
    ApeGeomDef *geom;

    Process__Q23IFF7CReaderPv(reader, &skeleton);
    geom = ApeBaseObjCast__H1Z10ApeGeomDef_Pv15ApeEBaseObjType_PX01(object, 0x11);
    __as__t10ApeTRefPtr1Z14ApeSkeletonDefP14ApeSkeletonDef(&geom->skeleton, skeleton);
    Release__14ApeSkeletonDef(skeleton);
    return 1;
}
