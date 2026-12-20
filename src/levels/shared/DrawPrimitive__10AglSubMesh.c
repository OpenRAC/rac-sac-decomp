/* DrawPrimitive__10AglSubMesh -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the display list on first use, then emits a VIF packet that
 * references it and closes it with two code words.
 */

struct AglSubMesh {
    unsigned char prefix[0x4C];
    void *displayList;      /* 0x4C */
    unsigned int quadwordCount; /* 0x50 */
};

extern void BuildDisplayList__10AglSubMesh(struct AglSubMesh *mesh);
extern void sceVif1PkRef(void *packet, void *data, unsigned int count, int a3, int t0, int t1);
extern void sceVif1PkCnt(void *packet, int value);
extern void sceVif1PkAddCode(void *packet, int value);

void DrawPrimitive__10AglSubMesh(struct AglSubMesh *self)
{
    if (self->displayList == 0) {
        BuildDisplayList__10AglSubMesh(self);
    }
    sceVif1PkRef((void *)0x70000010, self->displayList, self->quadwordCount, 0, 0, 0);
    sceVif1PkCnt((void *)0x70000010, 0);
    sceVif1PkAddCode((void *)0x70000010, 0x13000000);
    sceVif1PkAddCode((void *)0x70000010, 0);
}
