/* Serialize__17ApeCameraInstanceRQ33IFF14CameraInstance6Header -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Serializes the base instance, then, when the camera has no attached
 * link, hands the camera's sub-object a zero header through its
 * serialize hook.
 */

struct ApeCamSubObj {
    unsigned char pad00[0x48];
    short offset;                       /* 0x48 */
    unsigned char pad4A[0x2];
    void (*serialize)(void *base, void *hdr);   /* 0x4C */
};

struct ApeCameraInstance {
    unsigned char pad00[0xC];
    struct ApeCamSubObj *sub;           /* 0x0C */
    unsigned char pad10[0xCC - 0x10];
    void *link;                         /* 0xCC */
};

extern void Serialize__11ApeInstanceRQ33IFF3Obj6Header(void *self, void *hdr);

void Serialize__17ApeCameraInstanceRQ33IFF14CameraInstance6Header(struct ApeCameraInstance *self, void *hdr)
{
    Serialize__11ApeInstanceRQ33IFF3Obj6Header(self, hdr);
    if (self->link == 0)
        self->sub->serialize((char *)self + self->sub->offset, 0);
}
