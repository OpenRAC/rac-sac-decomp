/* GetKeyFloat__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the pair of keys around a time, starting from the given key, and
 * interpolates their values. Returns the index of the later key.
 */

typedef struct FloatKey {
    float time;                     /* 0x00 */
    float value;                    /* 0x04 */
} FloatKey;

typedef struct ApeAnimKeyStream {
    char pad_00[0x10];
    unsigned int keyCount;          /* 0x10 */
    FloatKey *keys;                 /* 0x14 */
} ApeAnimKeyStream;

static __inline__ float KeyTime(const FloatKey *key)
{
    return key->time;
}

static __inline__ unsigned int FindKey(const ApeAnimKeyStream *stream, const FloatKey *keys,
                                       unsigned int key, float *time, float *elapsed, float *ratio)
{
    while (1) {
        if (key != 0 && *time < KeyTime(&keys[key])) {
            key--;
        } else {
            break;
        }
    }
    while (1) {
        if (key < stream->keyCount - 1 && KeyTime(&keys[key]) <= *time) {
            key++;
        } else {
            break;
        }
    }
    if (KeyTime(&keys[key]) < *time) {
        *time = KeyTime(&keys[key]);
    }
    *elapsed = *time - KeyTime(&keys[key - 1]);
    *ratio = *elapsed / (KeyTime(&keys[key]) - KeyTime(&keys[key - 1]));
    return key;
}

unsigned int GetKeyFloat__16ApeAnimKeyStreamP16ApeAnimKeyStreamUifPf(ApeAnimKeyStream *stream, unsigned int key,
                                                                     float time, float *out)
{
    FloatKey *keys = stream->keys;
    float elapsed;
    float ratio;

    key = FindKey(stream, keys, key, &time, &elapsed, &ratio);
    *out = ratio * keys[key].value + (1.0f - ratio) * keys[key - 1].value;
    return key;
}
