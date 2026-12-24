/* SetRecordMode__11ApeInputMgrQ211ApeInputMgr11ERecordMode -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Changes the controller recording mode: closes the current recording, then opens
 * the file for writing (record) or reading (playback) with a fixed 60 Hz time step.
 */

struct ApeFile;

typedef struct FileVtable {
    char pad_00[0x10];
    short closeDelta;                       /* 0x10 */
    short pad_12;
    int (*close)(void *self);               /* 0x14 */
} FileVtable;

typedef struct ApeFile {
    char pad_00[0x110];
    const FileVtable *vtable;               /* 0x110 */
} ApeFile;

typedef struct ApeTime {
    int frame;                              /* 0x00 */
    float unk_04;                           /* 0x04 */
    float fixedStep;                        /* 0x08 */
} ApeTime;

typedef struct InputRecorder {
    int unk_00;                             /* 0x00 */
    ApeFile *file;                          /* 0x04 */
    int mode;                               /* 0x08 */
} InputRecorder;

extern InputRecorder D_FE_00248058;
extern const char D_FE_00130550[];          /* "pc:controller.bin" */
extern const char D_FE_00130568[];
extern const char D_FE_00130240[];

extern ApeTime *Inst__3Ape(void);
extern ApeFile *Open__7ApeFilePCcT1(const char *name, const char *mode);

void SetRecordMode__11ApeInputMgrQ211ApeInputMgr11ERecordMode(int mode)
{
    InputRecorder *recorder = &D_FE_00248058;

    recorder->mode = mode;
    if (recorder->file != 0) {
        recorder->file->vtable->close((char *)recorder->file + recorder->file->vtable->closeDelta);
        recorder->file = 0;
    }
    switch (mode) {
    case 1:
        Inst__3Ape()->fixedStep = 1.0f / 60.0f;
        recorder->file = Open__7ApeFilePCcT1(D_FE_00130550, D_FE_00130568);
        break;
    case 2:
        Inst__3Ape()->fixedStep = 1.0f / 60.0f;
        recorder->file = Open__7ApeFilePCcT1(D_FE_00130550, D_FE_00130240);
        break;
    }
}
