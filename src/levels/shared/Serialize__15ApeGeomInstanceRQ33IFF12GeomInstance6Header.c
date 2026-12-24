/* Serialize__15ApeGeomInstanceRQ33IFF12GeomInstance6Header -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Serializes the base instance, then, when the instance has no attached
 * pointer at 0xCC, passes the default geometry definition to the instance's
 * own virtual method 9.
 */

/* One virtual method: the adjustment of `this`, then the function. */
struct VMethod {
    short delta;                        /* 0x00 */
    short index;                        /* 0x02 */
    void (*func)(void *self, void *arg);    /* 0x04 */
};

struct ApeGeomInstance {
    char pad_00[0x0C];                  /* 0x00 */
    const struct VMethod *vtbl;         /* 0x0C */
    char pad_10[0xBC];                  /* 0x10 */
    void *ptr_CC;                       /* 0xCC */
};

extern void Serialize__11ApeInstanceRQ33IFF3Obj6Header(void *self, void *header);
extern void *GetDefault__13ApeGeomDefMgr(void);

void Serialize__15ApeGeomInstanceRQ33IFF12GeomInstance6Header(struct ApeGeomInstance *self, void *header)
{
    const struct VMethod *method;

    Serialize__11ApeInstanceRQ33IFF3Obj6Header(self, header);
    if (self->ptr_CC == 0) {
        method = &self->vtbl[9];
        method->func((char *)self + method->delta, GetDefault__13ApeGeomDefMgr());
    }
}
