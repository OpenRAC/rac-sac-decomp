/* TJZIP_TryDictionaryMatch__FUiPUcT1PPUcPUiT4 -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up the dictionary entry of a hash and measures how far it matches the
 * current position; on failure the entry is replaced by the current position.
 */

extern int g_numCollisions;
extern int g_numMatches;
extern int abs(int value);

int TJZIP_TryDictionaryMatch__FUiPUcT1PPUcPUiT4(unsigned int hash, unsigned char *cur, unsigned char *end,
                                                unsigned char **dictionary, unsigned int *offset,
                                                unsigned int *length)
{
    unsigned char *entry = dictionary[hash];

    if (entry != 0) {
        unsigned int distance = abs(cur - entry);

        if (distance >= 4 && (unsigned int)abs(cur - end) >= 4) {
            if (distance <= 0x7FFF) {
                if (entry[0] == cur[0] && entry[1] == cur[1] && entry[2] == cur[2] && entry[3] == cur[3]) {
                    unsigned int count = 4;
                    unsigned char *a = entry + 4;

                    g_numMatches++;
                    while (cur != a && *a == cur[count] && cur + count <= end) {
                        count++;
                        a++;
                    }
                    *length = count;
                    *offset = distance;
                    return 1;
                }
                g_numCollisions++;
                dictionary[hash] = cur;
            } else {
                dictionary[hash] = cur;
            }
        }
    } else {
        dictionary[hash] = cur;
    }
    return 0;
}
