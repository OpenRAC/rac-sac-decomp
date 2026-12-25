/* func_FE_089448 -- 940 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Decodes the interpolated alpha of a 4x4 DXT5 block and puts it into the pixels of the image.
 *
 * From the DDS Library (libs/ddslib/ddslib.c of GtkRadiant), which is based on code from
 * Nvidia's DDS example:
 * Copyright (c) 2003 Randy Reddig
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * Redistributions of source code must retain the above copyright notice, this list
 * of conditions and the following disclaimer.
 *
 * Redistributions in binary form must reproduce the above copyright notice, this
 * list of conditions and the following disclaimer in the documentation and/or
 * other materials provided with the distribution.
 *
 * Neither the names of the copyright holders nor the names of its contributors may
 * be used to endorse or promote products derived from this software without
 * specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON
 * ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

typedef struct {
    unsigned char r, g, b, a;
} ddsColor_t;

typedef struct {
    unsigned char alpha0;
    unsigned char alpha1;
    unsigned char stuff[6];
} ddsAlphaBlock3BitLinear_t;

void func_FE_089448(unsigned int *pixel, ddsAlphaBlock3BitLinear_t *alphaBlock, int width, unsigned int alphaZero)
{
    int row, pix;
    unsigned int stuff;
    unsigned char bits[4][4];
    unsigned short alphas[8];
    ddsColor_t aColors[4][4];

    alphas[0] = alphaBlock->alpha0;
    alphas[1] = alphaBlock->alpha1;
    if (alphas[0] > alphas[1]) {
        alphas[2] = (6 * alphas[0] + alphas[1]) / 7;
        alphas[3] = (5 * alphas[0] + 2 * alphas[1]) / 7;
        alphas[4] = (4 * alphas[0] + 3 * alphas[1]) / 7;
        alphas[5] = (3 * alphas[0] + 4 * alphas[1]) / 7;
        alphas[6] = (2 * alphas[0] + 5 * alphas[1]) / 7;
        alphas[7] = (alphas[0] + 6 * alphas[1]) / 7;
    } else {
        alphas[2] = (4 * alphas[0] + alphas[1]) / 5;
        alphas[3] = (3 * alphas[0] + 2 * alphas[1]) / 5;
        alphas[4] = (2 * alphas[0] + 3 * alphas[1]) / 5;
        alphas[5] = (alphas[0] + 4 * alphas[1]) / 5;
        alphas[6] = 0;
        alphas[7] = 255;
    }

    stuff = alphaBlock->stuff[0] | (alphaBlock->stuff[1] << 8) | (alphaBlock->stuff[2] << 16) | (alphaBlock->stuff[3] << 24);
    bits[0][0] = stuff & 7;
    stuff >>= 3;
    bits[0][1] = stuff & 7;
    stuff >>= 3;
    bits[0][2] = stuff & 7;
    stuff >>= 3;
    bits[0][3] = stuff & 7;
    stuff >>= 3;
    bits[1][0] = stuff & 7;
    stuff >>= 3;
    bits[1][1] = stuff & 7;
    stuff >>= 3;
    bits[1][2] = stuff & 7;
    stuff >>= 3;
    bits[1][3] = stuff & 7;

    stuff = alphaBlock->stuff[3] | (alphaBlock->stuff[4] << 8) | (alphaBlock->stuff[5] << 16);
    bits[2][0] = stuff & 7;
    stuff >>= 3;
    bits[2][1] = stuff & 7;
    stuff >>= 3;
    bits[2][2] = stuff & 7;
    stuff >>= 3;
    bits[2][3] = stuff & 7;
    stuff >>= 3;
    bits[3][0] = stuff & 7;
    stuff >>= 3;
    bits[3][1] = stuff & 7;
    stuff >>= 3;
    bits[3][2] = stuff & 7;
    stuff >>= 3;
    bits[3][3] = stuff & 7;

    for (row = 0; row < 4; row++) {
        for (pix = 0; pix < 4; pix++) {
            aColors[row][pix].r = 0;
            aColors[row][pix].g = 0;
            aColors[row][pix].b = 0;
            aColors[row][pix].a = alphas[bits[row][pix]];
        }
    }

    for (row = 0; row < 4; row++, pixel += width - 4) {
        for (pix = 0; pix < 4; pix++) {
            *pixel &= alphaZero;
            *pixel |= *(unsigned int *)&aColors[row][pix];
            pixel++;
        }
    }
}
