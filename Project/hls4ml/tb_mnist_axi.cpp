#include <cstdio>
#include "mnist_axi.h"

// Reads tb_images.txt (one image per line, 784 values 0..255)
// and tb_expected.txt (expected digit per image), runs the wrapper, compares.
int main() {
    FILE *fi = fopen("tb_images.txt", "r");
    FILE *fe = fopen("tb_expected.txt", "r");
    if (!fi || !fe) {
        printf("ERROR: cannot open tb_images.txt or tb_expected.txt\n");
        return 1;
    }
    int n = 0, ok = 0;
    while (true) {
        unsigned char px[784];
        bool got = true;
        for (int j = 0; j < 784; j++) {
            int v;
            if (fscanf(fi, "%d", &v) != 1) { got = false; break; }
            px[j] = (unsigned char)v;
        }
        if (!got) break;

        unsigned int words[196];
        for (int i = 0; i < 196; i++)
            words[i] = (unsigned int)px[4 * i] | ((unsigned int)px[4 * i + 1] << 8) |
                       ((unsigned int)px[4 * i + 2] << 16) | ((unsigned int)px[4 * i + 3] << 24);

        unsigned int d = 99;
        mnist_axi(words, &d);

        int e = -1;
        if (fscanf(fe, "%d", &e) != 1) { printf("ERROR: expected file too short\n"); return 1; }
        if ((int)d == e) ok++;
        else printf("Mismatch image %d: got %u, expected %d\n", n, d, e);
        n++;
    }
    fclose(fi); fclose(fe);
    printf("RESULT: matched %d / %d images\n", ok, n);
    return (n > 0 && ok == n) ? 0 : 1;
}
