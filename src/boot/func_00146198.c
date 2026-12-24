/* func_00146198 -- 8816 bytes.
 *
 * A function of the boot executable at 0x00146198; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Turns the eight speaker volumes of a sound into a matrix of levels, with
 * one row per output speaker and one column per channel of the sound. Judging
 * by the matrices, the output mode is mono (1), stereo (2), four speakers (3),
 * five (4), 5.1 (5), 7.1 (6) or surround encoded on two speakers (7). Mono
 * ignores the source mode. In the others, source mode 1 sends all channels to
 * the center, or to both front speakers where there is none; source mode 2, or
 * more than eight channels, sends even channels left and odd ones right.
 * Otherwise there is a fixed matrix for 1, 2, 4, 6 and, except in mode 7, 8
 * channels; source mode 3 is the six channel order left, center, right, back
 * left, back right, bass. Stores the number of columns, 0 if no matrix was
 * written, and returns 0.
 *
 * As in the retail, two channels in mono count as one column, and the second
 * level of the right side speaker in the six channel matrices of 7.1 takes
 * the left side volume. The two channel matrix of mode 7 adds its center
 * share to a zero, which the retail also does. Each matrix has a block of its
 * own inside its case, so that all of them share the same stack space.
 */

extern float sqrtf(float value);
extern void *memcpy(void *to, const void *from, unsigned int size);
extern void *func_001848AC(void *to, int value, unsigned int size);

int func_00146198(int mode, float frontLeft, float frontRight, float center, float bass,
                  float backLeft, float backRight, float sideLeft, float sideRight,
                  int channels, int sourceMode, float *levels, int *columns)
{
    int i;

    *columns = 0;
    switch (mode) {
    case 0:
        break;
    case 1:
        switch (channels) {
        case 1: {
            {
                float mix[1][1] = {
                    { sqrtf(frontLeft * frontLeft + center * center * 0.5f + backLeft * backLeft * 0.25f) }
                };

                memcpy(levels, mix, sizeof(mix));
                *columns = 1;
            }
            break;
        }
        case 2: {
            {
                float mix[1][2] = {
                    { sqrtf(frontLeft * frontLeft + center * center * 0.5f + backLeft * backLeft * 0.25f),
                      0.0f }
                };

                memcpy(levels, mix, sizeof(mix));
                *columns = 1;
            }
            break;
        }
        case 4: {
            {
                float mix[1][4] = {
                    { frontLeft, 0.0f, backLeft * 0.5f, 0.0f }
                };

                memcpy(levels, mix, sizeof(mix));
                *columns = 4;
            }
            break;
        }
        case 6: {
            {
                float mix[1][6] = {
                    { frontLeft, frontRight, center, bass, backLeft, backRight }
                };

                memcpy(levels, mix, sizeof(mix));
                *columns = 6;
            }
            break;
        }
        case 8: {
            {
                float mix[1][8] = {
                    { frontLeft,
                      frontRight,
                      center,
                      bass,
                      backLeft,
                      backRight,
                      sideLeft,
                      sideRight }
                };

                memcpy(levels, mix, sizeof(mix));
                *columns = 8;
            }
            break;
        }
        }
        break;
    case 2:
        if (sourceMode == 1) {
            func_001848AC(levels, 0, channels * 2 * sizeof(float));
            for (i = 0; i < channels; i++) {
                levels[i] = center * 0.707f;
                levels[channels + i] = center * 0.707f;
            }
            *columns = channels;
        } else if (sourceMode == 2 || channels > 8) {
            func_001848AC(levels, 0, channels * 2 * sizeof(float));
            for (i = 0; i < channels; i++) {
                if (i & 1) {
                    levels[channels + i] = frontRight;
                } else {
                    levels[i] = frontLeft;
                }
            }
            *columns = channels;
        } else {
            switch (channels) {
            case 1: {
                {
                    float mix[2][1] = {
                        { sqrtf(frontLeft * frontLeft + center * center * 0.5f + backLeft * backLeft * 0.25f) },
                        { sqrtf(frontRight * frontRight + center * center * 0.5f + backRight * backRight * 0.25f) }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 1;
                }
                break;
            }
            case 2: {
                {
                    float mix[2][2] = {
                        { sqrtf(frontLeft * frontLeft + center * center * 0.5f + backLeft * backLeft * 0.25f),
                          0.0f },
                        { 0.0f,
                          sqrtf(frontRight * frontRight + center * center * 0.5f + backRight * backRight * 0.25f) }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 2;
                }
                break;
            }
            case 4: {
                {
                    float mix[2][4] = {
                        { frontLeft, 0.0f, backLeft * 0.5f, 0.0f },
                        { 0.0f, frontRight, 0.0f, backRight * 0.5f }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 4;
                }
                break;
            }
            case 6:
                if (sourceMode == 3) {
                    {
                        float mix[2][6] = {
                            { frontLeft, center * 0.5f, 0.0f, backLeft * 0.5f, 0.0f, bass * 0.5f },
                            { 0.0f, center * 0.5f, frontRight, 0.0f, backRight * 0.5f, bass * 0.5f }
                        };

                        memcpy(levels, mix, sizeof(mix));
                    }
                } else {
                    {
                        float mix[2][6] = {
                            { frontLeft, 0.0f, center * 0.5f, bass * 0.5f, backLeft * 0.5f, 0.0f },
                            { 0.0f, frontRight, center * 0.5f, bass * 0.5f, 0.0f, backRight * 0.5f }
                        };

                        memcpy(levels, mix, sizeof(mix));
                    }
                }
                *columns = 6;
                break;
            case 8: {
                {
                    float mix[2][8] = {
                        { frontLeft, 0.0f, center * 0.5f, bass * 0.5f,
                          backLeft * 0.5f, 0.0f, sideLeft * 0.75f, 0.0f },
                        { 0.0f, frontRight, center * 0.5f, bass * 0.5f,
                          0.0f, backRight * 0.5f, 0.0f, sideRight * 0.75f }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 8;
                }
                break;
            }
            }
        }
        break;
    case 3:
        if (sourceMode == 1) {
            func_001848AC(levels, 0, channels * 4 * sizeof(float));
            for (i = 0; i < channels; i++) {
                levels[i] = center * 0.707f;
                levels[channels + i] = center * 0.707f;
            }
            *columns = channels;
        } else if (sourceMode == 2 || channels > 8) {
            func_001848AC(levels, 0, channels * 4 * sizeof(float));
            for (i = 0; i < channels; i++) {
                if (i & 1) {
                    levels[channels + i] = frontRight;
                } else {
                    levels[i] = frontLeft;
                }
            }
            *columns = channels;
        } else {
            switch (channels) {
            case 1: {
                {
                    float mix[4][1] = {
                        { frontLeft + center },
                        { frontRight + center },
                        { backLeft },
                        { backRight }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 1;
                }
                break;
            }
            case 2: {
                {
                    float mix[4][2] = {
                        { frontLeft, 0.0f },
                        { 0.0f, frontRight },
                        { backLeft, 0.0f },
                        { 0.0f, backRight }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 2;
                }
                break;
            }
            case 4: {
                {
                    float mix[4][4] = {
                        { frontLeft, 0.0f, 0.0f, 0.0f },
                        { 0.0f, frontRight, 0.0f, 0.0f },
                        { 0.0f, 0.0f, backLeft * 0.5f, 0.0f },
                        { 0.0f, 0.0f, 0.0f, backRight * 0.5f }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 4;
                }
                break;
            }
            case 6:
                if (sourceMode == 3) {
                    {
                        float mix[4][6] = {
                            { frontLeft, center * 0.5f, 0.0f, 0.0f, 0.0f, bass * 0.25f },
                            { 0.0f, center * 0.5f, frontRight, 0.0f, 0.0f, bass * 0.25f },
                            { 0.0f, 0.0f, 0.0f, backLeft, 0.0f, bass * 0.25f },
                            { 0.0f, 0.0f, 0.0f, 0.0f, backRight, bass * 0.25f }
                        };

                        memcpy(levels, mix, sizeof(mix));
                    }
                } else {
                    {
                        float mix[4][6] = {
                            { frontLeft, 0.0f, center * 0.5f, bass * 0.25f, 0.0f, 0.0f },
                            { 0.0f, frontRight, center * 0.5f, bass * 0.25f, 0.0f, 0.0f },
                            { 0.0f, 0.0f, 0.0f, bass * 0.25f, backLeft, 0.0f },
                            { 0.0f, 0.0f, 0.0f, bass * 0.25f, 0.0f, backRight }
                        };

                        memcpy(levels, mix, sizeof(mix));
                    }
                }
                *columns = 6;
                break;
            case 8: {
                {
                    float mix[4][8] = {
                        { frontLeft, 0.0f, center * 0.5f, bass * 0.25f, 0.0f, 0.0f, sideLeft * 0.5f, 0.0f },
                        { 0.0f, frontRight, center * 0.5f, bass * 0.25f, 0.0f, 0.0f, 0.0f, sideRight * 0.5f },
                        { 0.0f, 0.0f, 0.0f, bass * 0.25f, backLeft, 0.0f, sideLeft * 0.5f, 0.0f },
                        { 0.0f, 0.0f, 0.0f, bass * 0.25f, 0.0f, backRight, 0.0f, sideRight * 0.5f }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 8;
                }
                break;
            }
            }
        }
        break;
    case 4:
        if (sourceMode == 1) {
            func_001848AC(levels, 0, channels * 5 * sizeof(float));
            for (i = 0; i < channels; i++) {
                levels[channels * 2 + i] = center;
            }
            *columns = channels;
        } else if (sourceMode == 2 || channels > 8) {
            func_001848AC(levels, 0, channels * 5 * sizeof(float));
            for (i = 0; i < channels; i++) {
                if (i & 1) {
                    levels[channels + i] = frontRight;
                } else {
                    levels[i] = frontLeft;
                }
            }
            *columns = channels;
        } else {
            switch (channels) {
            case 1: {
                {
                    float mix[5][1] = {
                        { frontLeft },
                        { frontRight },
                        { center },
                        { backLeft },
                        { backRight }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 1;
                }
                break;
            }
            case 2: {
                {
                    float mix[5][2] = {
                        { frontLeft, 0.0f },
                        { 0.0f, frontRight },
                        { center * 0.5f, center * 0.5f },
                        { backLeft, 0.0f },
                        { 0.0f, backRight }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 2;
                }
                break;
            }
            case 4: {
                {
                    float mix[5][4] = {
                        { frontLeft, 0.0f, 0.0f, 0.0f },
                        { 0.0f, frontRight, 0.0f, 0.0f },
                        { center * 0.5f, center * 0.5f, 0.0f, 0.0f },
                        { 0.0f, 0.0f, backLeft, 0.0f },
                        { 0.0f, 0.0f, 0.0f, backRight }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 4;
                }
                break;
            }
            case 6:
                if (sourceMode == 3) {
                    {
                        float mix[5][6] = {
                            { frontLeft, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                            { 0.0f, 0.0f, frontRight, 0.0f, 0.0f, 0.0f },
                            { 0.0f, center, 0.0f, 0.0f, 0.0f, 0.0f },
                            { 0.0f, 0.0f, 0.0f, backLeft, 0.0f, 0.0f },
                            { 0.0f, 0.0f, 0.0f, 0.0f, backRight, 0.0f }
                        };

                        memcpy(levels, mix, sizeof(mix));
                    }
                } else {
                    {
                        float mix[5][6] = {
                            { frontLeft, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                            { 0.0f, frontRight, 0.0f, 0.0f, 0.0f, 0.0f },
                            { 0.0f, 0.0f, center, 0.0f, 0.0f, 0.0f },
                            { 0.0f, 0.0f, 0.0f, 0.0f, backLeft, 0.0f },
                            { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, backRight }
                        };

                        memcpy(levels, mix, sizeof(mix));
                    }
                }
                *columns = 6;
                break;
            case 8: {
                {
                    float mix[5][8] = {
                        { frontLeft, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sideLeft * 0.5f, 0.0f },
                        { 0.0f, frontRight, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sideRight * 0.5f },
                        { 0.0f, 0.0f, center, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                        { 0.0f, 0.0f, 0.0f, 0.0f, backLeft, 0.0f, sideLeft * 0.5f, 0.0f },
                        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, backRight, 0.0f, sideRight * 0.5f }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 8;
                }
                break;
            }
            }
        }
        break;
    case 5:
        if (sourceMode == 1) {
            func_001848AC(levels, 0, channels * 6 * sizeof(float));
            for (i = 0; i < channels; i++) {
                levels[channels * 2 + i] = center;
            }
            *columns = channels;
        } else if (sourceMode == 2 || channels > 8) {
            func_001848AC(levels, 0, channels * 6 * sizeof(float));
            for (i = 0; i < channels; i++) {
                if (i & 1) {
                    levels[channels + i] = frontRight;
                } else {
                    levels[i] = frontLeft;
                }
            }
            *columns = channels;
        } else {
            switch (channels) {
            case 1: {
                {
                    float mix[6][1] = {
                        { frontLeft },
                        { frontRight },
                        { center },
                        { bass },
                        { backLeft },
                        { backRight }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 1;
                }
                break;
            }
            case 2: {
                {
                    float mix[6][2] = {
                        { frontLeft, 0.0f },
                        { 0.0f, frontRight },
                        { center * 0.5f, center * 0.5f },
                        { bass * 0.5f, bass * 0.5f },
                        { backLeft, 0.0f },
                        { 0.0f, backRight }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 2;
                }
                break;
            }
            case 4: {
                {
                    float mix[6][4] = {
                        { frontLeft, 0.0f, 0.0f, 0.0f },
                        { 0.0f, frontRight, 0.0f, 0.0f },
                        { center * 0.5f, center * 0.5f, 0.0f, 0.0f },
                        { bass * 0.5f, bass * 0.5f, 0.0f, 0.0f },
                        { 0.0f, 0.0f, backLeft, 0.0f },
                        { 0.0f, 0.0f, 0.0f, backRight }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 4;
                }
                break;
            }
            case 6:
                if (sourceMode == 3) {
                    {
                        float mix[6][6] = {
                            { frontLeft, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                            { 0.0f, 0.0f, frontRight, 0.0f, 0.0f, 0.0f },
                            { 0.0f, center, 0.0f, 0.0f, 0.0f, 0.0f },
                            { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, bass },
                            { 0.0f, 0.0f, 0.0f, backLeft, 0.0f, 0.0f },
                            { 0.0f, 0.0f, 0.0f, 0.0f, backRight, 0.0f }
                        };

                        memcpy(levels, mix, sizeof(mix));
                    }
                } else {
                    {
                        float mix[6][6] = {
                            { frontLeft, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                            { 0.0f, frontRight, 0.0f, 0.0f, 0.0f, 0.0f },
                            { 0.0f, 0.0f, center, 0.0f, 0.0f, 0.0f },
                            { 0.0f, 0.0f, 0.0f, bass, 0.0f, 0.0f },
                            { 0.0f, 0.0f, 0.0f, 0.0f, backLeft, 0.0f },
                            { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, backRight }
                        };

                        memcpy(levels, mix, sizeof(mix));
                    }
                }
                *columns = 6;
                break;
            case 8: {
                {
                    float mix[6][8] = {
                        { frontLeft, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sideLeft * 0.5f, 0.0f },
                        { 0.0f, frontRight, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sideRight * 0.5f },
                        { 0.0f, 0.0f, center, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                        { 0.0f, 0.0f, 0.0f, bass, 0.0f, 0.0f, 0.0f, 0.0f },
                        { 0.0f, 0.0f, 0.0f, 0.0f, backLeft, 0.0f, sideLeft * 0.5f, 0.0f },
                        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, backRight, 0.0f, sideRight * 0.5f }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 8;
                }
                break;
            }
            }
        }
        break;
    case 6:
        if (sourceMode == 1) {
            func_001848AC(levels, 0, channels * 8 * sizeof(float));
            for (i = 0; i < channels; i++) {
                levels[channels * 2 + i] = center;
            }
            *columns = channels;
        } else if (sourceMode == 2 || channels > 8) {
            func_001848AC(levels, 0, channels * 8 * sizeof(float));
            for (i = 0; i < channels; i++) {
                if (i & 1) {
                    levels[channels + i] = frontRight;
                } else {
                    levels[i] = frontLeft;
                }
            }
            *columns = channels;
        } else {
            switch (channels) {
            case 1: {
                {
                    float mix[8][1] = {
                        { frontLeft },
                        { frontRight },
                        { center },
                        { bass },
                        { backLeft },
                        { backRight },
                        { sideLeft },
                        { sideRight }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 1;
                }
                break;
            }
            case 2: {
                {
                    float mix[8][2] = {
                        { frontLeft, 0.0f },
                        { 0.0f, frontRight },
                        { center * 0.5f, center * 0.5f },
                        { bass * 0.5f, bass * 0.5f },
                        { backLeft, 0.0f },
                        { 0.0f, backRight },
                        { sideLeft, 0.0f },
                        { 0.0f, sideRight }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 2;
                }
                break;
            }
            case 4: {
                {
                    float mix[8][4] = {
                        { frontLeft, 0.0f, 0.0f, 0.0f },
                        { 0.0f, frontRight, 0.0f, 0.0f },
                        { center * 0.5f, center * 0.5f, 0.0f, 0.0f },
                        { bass * 0.5f, bass * 0.5f, 0.0f, 0.0f },
                        { 0.0f, 0.0f, backLeft * 0.5f, 0.0f },
                        { 0.0f, 0.0f, 0.0f, backRight * 0.5f },
                        { 0.0f, 0.0f, sideLeft * 0.5f, 0.0f },
                        { 0.0f, 0.0f, 0.0f, sideRight * 0.5f }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 4;
                }
                break;
            }
            case 6:
                if (sourceMode == 3) {
                    {
                        float mix[8][6] = {
                            { frontLeft, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                            { 0.0f, 0.0f, frontRight, 0.0f, 0.0f, 0.0f },
                            { 0.0f, center, 0.0f, 0.0f, 0.0f, 0.0f },
                            { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, bass },
                            { 0.0f, 0.0f, 0.0f, backLeft, 0.0f, 0.0f },
                            { 0.0f, 0.0f, 0.0f, 0.0f, backRight, 0.0f },
                            { sideLeft * 0.5f, 0.0f, 0.0f, sideLeft * 0.5f, 0.0f, 0.0f },
                            { 0.0f, 0.0f, sideRight * 0.5f, 0.0f, sideLeft * 0.5f, 0.0f }
                        };

                        memcpy(levels, mix, sizeof(mix));
                    }
                } else {
                    {
                        float mix[8][6] = {
                            { frontLeft, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                            { 0.0f, frontRight, 0.0f, 0.0f, 0.0f, 0.0f },
                            { 0.0f, 0.0f, center, 0.0f, 0.0f, 0.0f },
                            { 0.0f, 0.0f, 0.0f, bass, 0.0f, 0.0f },
                            { 0.0f, 0.0f, 0.0f, 0.0f, backLeft, 0.0f },
                            { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, backRight },
                            { sideLeft * 0.5f, 0.0f, 0.0f, 0.0f, sideLeft * 0.5f, 0.0f },
                            { 0.0f, sideRight * 0.5f, 0.0f, 0.0f, 0.0f, sideLeft * 0.5f }
                        };

                        memcpy(levels, mix, sizeof(mix));
                    }
                }
                *columns = 6;
                break;
            case 8: {
                {
                    float mix[8][8] = {
                        { frontLeft, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                        { 0.0f, frontRight, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                        { 0.0f, 0.0f, center, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
                        { 0.0f, 0.0f, 0.0f, bass, 0.0f, 0.0f, 0.0f, 0.0f },
                        { 0.0f, 0.0f, 0.0f, 0.0f, backLeft, 0.0f, 0.0f, 0.0f },
                        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, backRight, 0.0f, 0.0f },
                        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sideLeft, 0.0f },
                        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, sideRight }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 8;
                }
                break;
            }
            }
        }
        break;
    case 7:
        if (sourceMode == 1) {
            func_001848AC(levels, 0, channels * 2 * sizeof(float));
            for (i = 0; i < channels; i++) {
                levels[i] = center * 0.707f;
                levels[channels + i] = center * 0.707f;
            }
            *columns = channels;
        } else if (sourceMode == 2 || channels > 8) {
            func_001848AC(levels, 0, channels * 2 * sizeof(float));
            for (i = 0; i < channels; i++) {
                if (i & 1) {
                    levels[channels + i] = frontRight;
                } else {
                    levels[i] = frontLeft;
                }
            }
            *columns = channels;
        } else {
            float frontLeftPower = frontLeft * frontLeft;
            float frontRightPower = frontRight * frontRight;
            float centerPower = center * center;
            float backLeftPower = backLeft * backLeft;
            float backRightPower = backRight * backRight;

            switch (channels) {
            case 1: {
                {
                    float mix[2] = {
                        frontLeftPower + centerPower * 0.707f + backLeftPower * -0.872f + backRightPower * -0.49f,
                        frontRightPower + centerPower * 0.707f + backLeftPower * 0.49f + backRightPower * 0.872f
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 1;
                }
                break;
            }
            case 2: {
                {
                    float mix[2][2] = {
                        { frontLeftPower + centerPower * 0.707f + backLeftPower * -0.872f,
                          0.0f + centerPower * 0.707f + backRightPower * -0.49f },
                        { 0.0f + centerPower * 0.707f + backLeftPower * 0.49f,
                          frontRightPower + centerPower * 0.707f + backRightPower * 0.872f }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 2;
                }
                break;
            }
            case 4: {
                {
                    float mix[2][4] = {
                        { frontLeftPower, 0.0f, backLeftPower * 0.5f, 0.0f },
                        { 0.0f, frontRightPower, 0.0f, backRightPower * 0.5f }
                    };

                    memcpy(levels, mix, sizeof(mix));
                    *columns = 4;
                }
                break;
            }
            case 6:
                if (sourceMode == 3) {
                    {
                        float mix[2][6] = {
                            { frontLeftPower, centerPower * 0.5f, 0.0f, backLeftPower, 0.0f, bass * 0.5f },
                            { 0.0f, centerPower * 0.5f, frontRightPower, 0.0f, backRightPower, bass * 0.5f }
                        };

                        memcpy(levels, mix, sizeof(mix));
                    }
                } else {
                    {
                        float mix[2][6] = {
                            { frontLeftPower, 0.0f, centerPower * 0.5f, bass * 0.5f, backLeftPower, 0.0f },
                            { 0.0f, frontRightPower, centerPower * 0.5f, bass * 0.5f, 0.0f, backRightPower }
                        };

                        memcpy(levels, mix, sizeof(mix));
                    }
                }
                *columns = 6;
                break;
            }
        }
        break;
    }
    return 0;
}
