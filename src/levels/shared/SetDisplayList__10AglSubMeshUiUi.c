/* Point to the submesh's display list and store its length in quadwords. */

struct DisplayListStorage {
    unsigned char prefix[0x14];
    void *commands;
};

struct AglSubMesh {
    unsigned char prefix[0x4C];
    void *displayList;
    unsigned int quadwordCount;
};

extern struct DisplayListStorage *D_FE_256818;
extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);
extern void *ApePtrAdd__H1Zv_PX01Ui_PX01(void *pointer, unsigned int offset);

void SetDisplayList__10AglSubMeshUiUi(struct AglSubMesh *mesh, unsigned int offset,
                                     unsigned int bytes)
{
    mesh->displayList = ApePtrAdd__H1Zv_PX01Ui_PX01(D_FE_256818->commands, offset);
    mesh->quadwordCount = ApeAlign__H1ZUi_X01Ui_X01(bytes, 16) >> 4;
}
