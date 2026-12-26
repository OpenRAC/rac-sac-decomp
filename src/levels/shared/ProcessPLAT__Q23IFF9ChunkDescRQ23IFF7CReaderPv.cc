/* ProcessPLAT__Q23IFF9ChunkDescRQ23IFF7CReaderPv -- 180 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the platform chunk of a file and tells the reader to swap the bytes of the data when the
 * platform is number zero. Files of version zero have no flags. Returns 1.
 *
 * As in the retail code, the flags are read from the file and never used, and for version zero
 * they are cleared a second time.
 */

extern "C" {

void *memset(void *dst, int value, unsigned int size);

extern const char D_FE_00130360[];
extern const char D_FE_00130368[];
extern const char D_FE_00130378[];

}

struct ApeFile;

struct Platform {
    unsigned char platform;                 /* 0x00 */
    unsigned char flags;                    /* 0x01 */
};

namespace IFF {

class CReader {
public:
    struct Flags {
        unsigned char bits;                 /* 2: swap the bytes of the data */

        /* Sets or clears one flag. */
        void Set(int flag, bool on)
        {
            bits &= ~flag;
            bits |= on ? flag : 0;
        }
    };

    void *stack;                            /* 0x00 */
    ApeFile *file;                          /* 0x04 */
    unsigned int bytesRead;                 /* 0x08 */
    Flags flags;                            /* 0x0C */

    int Read(unsigned char &value, const char *name);
};

}

extern "C" int ProcessPLAT__Q23IFF9ChunkDescRQ23IFF7CReaderPv(IFF::CReader &reader, void *user)
{
    Platform platform;
    unsigned char version;

    memset(&platform, 0, sizeof(platform));
    version = 1;
    reader.Read(version, D_FE_00130360);
    reader.Read(platform.platform, D_FE_00130368);
    if (version != 0) {
        reader.Read(platform.flags, D_FE_00130378);
    } else {
        platform.flags = 0;
    }
    if (platform.platform == 0) {
        reader.flags.Set(2, true);
    } else {
        reader.flags.Set(2, false);
    }
    return 1;
}
