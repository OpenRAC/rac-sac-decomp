/* func_00165FA0 -- 752 bytes.
 *
 * Gives a new sound the settings of one entry of a sound bank: the frequency,
 * the volume, the pan and the priority, and the two distances for sounds in
 * space. The pan of the entry is a number from 0 to 255 and becomes one from -1
 * to 1. Then adds the markers of the entry, which have a name or are only
 * positions, and numbers them. Returns 0 or the error of the call that sets the
 * defaults or the distances; the error for a sound that is not in space and the
 * errors of the other calls are ignored.
 */

typedef struct Description {
    char name[0x100];           /* 0x000 */
    int format;                 /* 0x100 */
    int channels;               /* 0x104 */
    int frequency;              /* 0x108 */
    unsigned int lengthBytes;   /* 0x10C */
    unsigned int length;        /* 0x110 */
    unsigned int blockAlign;    /* 0x114 */
    int loopStart;              /* 0x118 */
    int loopEnd;                /* 0x11C */
    unsigned int mode;          /* 0x120 */
    unsigned int speakers;      /* 0x124 */
} Description;                  /* 0x128 */

typedef struct Entry {
    unsigned short size;        /* 0x00 */
    char name[0x1E];            /* 0x02 */
    unsigned int length;        /* 0x20 */
    unsigned int lengthBytes;   /* 0x24 */
    int loopStart;              /* 0x28 */
    int loopEnd;                /* 0x2C */
    unsigned int mode;          /* 0x30 */
    int frequency;              /* 0x34 */
    unsigned short volume;      /* 0x38 */
    short pan;                  /* 0x3A */
    unsigned short priority;    /* 0x3C */
    unsigned short channels;    /* 0x3E */
    float minDistance;          /* 0x40 */
    float maxDistance;          /* 0x44 */
    int unk_48;
    int unk_4C;
} Entry;

typedef struct NamedMarker {
    unsigned int offset;        /* 0x000 */
    char name[0x100];           /* 0x004 */
} NamedMarker;                  /* 0x104 */

/* The markers of an entry follow this header: named ones or only offsets. */
typedef struct MarkerTable {
    int unk_0;
    int count;                  /* 0x4 */
} MarkerTable;

typedef struct Codec {
    char pad_000[0xF0];
    unsigned int mode;          /* 0x0F0 */
    char pad_0F4[0x28];
    unsigned int flags;         /* 0x11C */
    char pad_120[0x18];
    Entry **entries;            /* 0x138 */
    char pad_13C[4];
    Entry *common;              /* 0x140 */
    char pad_144[0xC];
    MarkerTable **markers;      /* 0x150 */
    char pad_154[0x4];
    int channels;               /* 0x158 */
} Codec;

typedef struct VirtualEntry {
    short delta;
    short index;
    int (*function)();
} VirtualEntry;

typedef struct Sound {
    char pad_000[0x130];
    VirtualEntry *methods;      /* 0x130 */
} Sound;

typedef int SetDefaults(void *self, float frequency, float volume, float pan, int priority);
typedef int SetDistances(void *self, float minDistance, float maxDistance);

extern int func_00166290(Codec *self, int index, Description *description);
extern int func_001530B0(Sound *sound);

/* Gives the number of markers of an entry; an entry without a table has none. */
static __inline__ int CountMarkers(Codec *self, int index, int *count)
{
    if (!self->markers[index])
        *count = 0;
    else
        *count = self->markers[index]->count;
    return 0;
}

int func_00165FA0(Codec *self, int index, Sound *sound)
{
    Description description;
    Entry entry;
    VirtualEntry *method;
    int result;

    func_00166290(self, index, &description);
    if (!(self->mode & 0x80)) self->channels = description.channels;
    entry = *((self->flags & 2) ? self->common : self->entries[index]);

    method = &sound->methods[10];
    result = ((SetDefaults *)method->function)(
        (char *)sound + method->delta, (float)entry.frequency, (float)entry.volume / 255.0f,
        entry.pan == 0 ? -1.0f : entry.pan == 255 ? 1.0f : entry.pan == 128 ? 0.0f :
            (float)entry.pan / 255.0f * 2.0f - 1.0f, entry.priority);
    if (result) return result;
    result = ((SetDistances *)sound->methods[14].function)((char *)sound + sound->methods[14].delta,
                                                          entry.minDistance, entry.maxDistance);
    if (result && result != 48) return result;

    if (self->markers) {
        int i;
        int count;

        CountMarkers(self, index, &count);
        for (i = 0; i < count; i++) {
            unsigned int offset;
            const char *name;
            const char *data = (const char *)self->markers[index];

            data += sizeof(MarkerTable);
            if (self->entries[index]->mode & 0x4000) {
                name = 0;
                offset = ((const unsigned int *)data)[i];
            } else {
                const NamedMarker *marker = &((const NamedMarker *)data)[i];

                offset = marker->offset;
                name = marker->name;
            }
            sound->methods[37].function((char *)sound + sound->methods[37].delta, offset, 2, name, 0, index, 0);
        }
        func_001530B0(sound);
    }
    return 0;
}
