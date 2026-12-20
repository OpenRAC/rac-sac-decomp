/* UpdateLoadScreen__3Ape -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the load-screen update to the object held by the ape instance,
 * if that object is present.
 */

struct ApeLoadVt {
    unsigned char pad_00[0x10];
    short offset;                       /* 0x10 */
    unsigned char pad_12[2];
    void (*fn)(void *self);             /* 0x14 */
};

struct ApeLoadObj {
    unsigned char pad_00[0x14];
    const struct ApeLoadVt *vt;         /* 0x14 */
};

struct ApeInstance {
    unsigned char pad_00[0x14];
    struct ApeLoadObj *obj;             /* 0x14 */
};

extern struct ApeInstance *Inst__3Ape(void);

void UpdateLoadScreen__3Ape(void)
{
    if (Inst__3Ape()->obj != 0) {
        struct ApeLoadObj *o = Inst__3Ape()->obj;
        const struct ApeLoadVt *vt = o->vt;
        vt->fn((unsigned char *)o + vt->offset);
    }
}
