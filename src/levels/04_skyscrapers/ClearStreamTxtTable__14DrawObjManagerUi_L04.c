/* Release the streamed texture and invalidate the entry identifier. */

struct StreamTexture {
    int id;
    void *texture;
};

struct DrawObjManager {
    unsigned char prefix[0x24400];
    struct StreamTexture streams[0];
};

extern void ReleaseStreamTxt__14DrawObjManagerUi(struct DrawObjManager *self,
                                                 unsigned int index);

void ClearStreamTxtTable__14DrawObjManagerUi(struct DrawObjManager *self,
                                            unsigned int index)
{
    ReleaseStreamTxt__14DrawObjManagerUi(self, index);
    self->streams[index].id = -1;
}
