/* __10ApePs2FilePCc -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a disc file object that is not open yet.
 */

typedef struct ApePs2FileRequest {
    void *buffer;                   /* 0x00 */
    int size;                       /* 0x04 */
    int semaphore;                  /* 0x08 */
    int thread;                     /* 0x0C */
} ApePs2FileRequest;

typedef struct ApePs2File {
    char pad_000[0x110];
    const void *vtable;             /* 0x110 */
    char pad_114[4];
    int descriptor;                 /* 0x118 */
    int size;                       /* 0x11C */
    char pad_120[4];
    ApePs2FileRequest request;      /* 0x124 */
} ApePs2File;

extern const char _vt$10ApePs2File[];
extern ApePs2File *__7ApeFilePCc(ApePs2File *self, const char *name);

static __inline__ void InitRequest(ApePs2FileRequest *request)
{
    request->buffer = 0;
    request->semaphore = -1;
    request->thread = -1;
    request->size = 0;
}

ApePs2File *__10ApePs2FilePCc(ApePs2File *self, const char *name)
{
    __7ApeFilePCc(self, name);
    self->vtable = _vt$10ApePs2File;
    self->descriptor = 0;
    self->size = 0;
    InitRequest(&self->request);
    return self;
}
