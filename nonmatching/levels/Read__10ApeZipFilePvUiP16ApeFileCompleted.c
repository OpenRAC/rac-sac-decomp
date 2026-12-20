/* Read__10ApeZipFilePvUiP16ApeFileCompleted -- 68 bytes. FE.REL 0x0A27A0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x28; 6 of 17 words differ. The compiled body
 * is 64 bytes.
 * Retail copies the call result into a different register before adding it
 * to the running total; the compiled code adds directly from the return
 * register. That removes one instruction, so the compiled function is
 * shorter and the tail shifts by a word. The class is an extra register
 * copy (register allocation).
 *
 * Copies the zip file's current value into its directory node, reads
 * through that node, and adds the number of bytes read to the file's
 * running total.
 *
 * Reopen with the byte count added to bytesRead through a small static
 * inline helper that takes the read count as its argument, since the retail
 * copy into the first argument register looks like an inlined call's
 * argument being staged before the add.
 */
struct ApeZipNode;

extern unsigned int ReadCurFile__19ApeZipDirectoryNodePvUi(struct ApeZipNode *node,
                                                           void *data, unsigned int size);

struct ApeZipNode {
    unsigned char pad_00[0x78];
    unsigned int curValue;      /* 0x78 */
};

struct ApeZipFile {
    unsigned char pad_00[0x100];
    unsigned int bytesRead;     /* 0x100 */
    unsigned char pad_104[0x14];
    struct ApeZipNode *node;    /* 0x118 */
    unsigned int value;         /* 0x11C */
};

void Read__10ApeZipFilePvUiP16ApeFileCompleted(struct ApeZipFile *self, void *data,
                                               unsigned int size, void *completed)
{
    self->node->curValue = self->value;
    self->bytesRead += ReadCurFile__19ApeZipDirectoryNodePvUi(self->node, data, size);
}
