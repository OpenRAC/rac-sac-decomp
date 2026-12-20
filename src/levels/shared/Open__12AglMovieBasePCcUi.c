/* Open__12AglMovieBasePCcUi -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Opens a movie file by name on the device path, selecting one sound track.
 * Returns 1 on success; on failure the open handle is still stored and an
 * error message is logged, and 0 is returned.
 */

struct AglMovieBase {
    char name[0x100];   /* 0x000 */
    void *handle;       /* 0x100 */
    int flag;           /* 0x104 */
};

extern char *Strcpy__9ApeStringPcPCc(char *dest, const char *src);
extern char *MakeDeviceName__10ApePs2FilePCc(const char *name);
extern void BinkSetSoundTrack(unsigned int count, unsigned int *tracks);
extern void *BinkOpen(const char *path, unsigned int flags);
extern char *Make__9ApeStringPCce(const char *fmt, ...);
extern void Warn__6ApeLogPCce(const char *msg, ...);
extern const char D_FE_001123F0[];

int Open__12AglMovieBasePCcUi(struct AglMovieBase *self, const char *name, unsigned int track)
{
    unsigned int soundTrack;
    char *devicePath;
    void *handle;

    soundTrack = track;
    Strcpy__9ApeStringPcPCc((char *)self, name);
    devicePath = MakeDeviceName__10ApePs2FilePCc(name);
    BinkSetSoundTrack(1, &soundTrack);
    handle = BinkOpen(devicePath, 0x4000);
    self->handle = handle;
    if (handle == 0) {
        Warn__6ApeLogPCce(Make__9ApeStringPCce(D_FE_001123F0, devicePath));
        return 0;
    }
    self->flag = 0;
    return 1;
}
