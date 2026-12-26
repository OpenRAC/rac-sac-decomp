/* DSAMP_LoadFile__FPCcPP4VEC3PUi -- 1048 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a text file of sample points. A line that starts with "AddSamp:" gives three numbers; a
 * line with a number missing is skipped. The points replace the list the caller holds; the text is
 * cut at blanks, tabs and line ends.
 * The samples are counted twice with the same variable. The first pass takes every line for a
 * sample, which gives the room that the list needs, and the second pass counts the samples that
 * were read. The retail code keeps both numbers in one saved register, the eighth, although the
 * first pass leaves the seven before it free, and no form with two variables matches.
 * Returns 1, or 0 when the file does not open, holds no point or there is no memory for the
 * list. In the last two cases the list read so far is not released.
 * As in the retail code, the token is emptied in front of each line and each number, although the
 * scan ends it again before it is read. A number starts as the largest float and gets it once more
 * when it is missing.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

/* The largest float stands for a number that is missing. */
#define MISSING 3.40282347e38f

extern const char D_FE_00124AE8[];
extern const char D_FE_00125058[];
extern const char D_FE_00124A50[];
extern int *HIT_fopen_easy__FPCcT0(const char *path, const char *mode);
extern char *HIT_fgets__FPciPi(char *line, int size, int *file);
extern int HIT_fseek__FPii9SEEKPARAM(int *file, int offset, int origin);
extern int HIT_fclose__FPi(int *file);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);
extern unsigned int strlen(const char *text);
extern int strcasecmp(const char *first, const char *second);
extern int sscanf(const char *text, const char *format, ...);

static __inline__ void *Allocate(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

static __inline__ void Free(void *memory)
{
    if (memory != 0) {
        _Free__6ApeMemPv10ApeMemPool(memory, 0);
    }
}

static __inline__ void SetAll(VEC3 *vec, float value)
{
    vec->x = value;
    vec->y = value;
    vec->z = value;
}

int DSAMP_LoadFile__FPCcPP4VEC3PUi(const char *path, VEC3 **samples, unsigned int *sampleCount)
{
    char token[0x80];
    char buffer[0x80];
    VEC3 sample;
    int result = 1;
    int *file = HIT_fopen_easy__FPCcT0(path, D_FE_00124AE8);
    VEC3 *list;
    int count;
    int i;

    if (file == 0) {
        result = 0;
    } else {
        char *line;

        count = 1;
        token[0] = 0;
        buffer[0] = 0;
        while (HIT_fgets__FPciPi(buffer, 0x80, file) != 0) {
            count++;
        }
        list = Allocate(count * sizeof(VEC3));
        HIT_fseek__FPii9SEEKPARAM(file, 0, 2);
        count = 0;
        while ((line = HIT_fgets__FPciPi(buffer, 0x80, file)) != 0) {
            int length;

            token[0] = 0;
            length = strlen(line);
            for (i = 0; i < length; i++) {
                if (line[i] == ' ') {
                    break;
                }
                if (line[i] == '\t') {
                    break;
                }
                if (line[i] == '\n') {
                    break;
                }
                if (line[i] == '\r') {
                    break;
                }
                token[i] = line[i];
            }
            token[i] = 0;
            if (strcasecmp(D_FE_00125058, token) == 0) {
                /* The numbers follow the name. */
                int pos = i;
                unsigned int j;

                SetAll(&sample, MISSING);
                for (j = 0; j < 3; j++) {
                    int start;
                    float *value;

                    token[0] = 0;
                    while ((line[pos] == ' ' || line[pos] == '\t') && pos <= length) {
                        pos++;
                    }
                    for (start = pos; pos < length; pos++) {
                        if (line[pos] == ' ') {
                            break;
                        }
                        if (line[pos] == '\t') {
                            break;
                        }
                        if (line[pos] == '\n') {
                            break;
                        }
                        if (line[pos] == '\r') {
                            break;
                        }
                        token[pos - start] = line[pos];
                    }
                    token[pos - start] = 0;
                    value = &sample.x + j;
                    if (sscanf(token, D_FE_00124A50, value) != 1) {
                        *value = MISSING;
                    }
                }
                if (sample.x != MISSING && sample.y != MISSING && sample.z != MISSING) {
                    list[count] = sample;
                    count++;
                }
            }
        }
        if (count == 0) {
            result = 0;
        } else {
            VEC3 *copy;

            *sampleCount = count;
            Free(*samples);
            copy = Allocate(count * sizeof(VEC3));
            if (copy == 0) {
                result = 0;
            } else {
                for (i = 0; i < count; i++) {
                    copy[i].x = list[i].x;
                    copy[i].y = list[i].y;
                    copy[i].z = list[i].z;
                }
                *samples = copy;
                Free(list);
            }
        }
    }
    if (file != 0) {
        HIT_fclose__FPi(file);
    }
    return result;
}
