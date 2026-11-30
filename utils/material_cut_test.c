#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // E12 feed rates in 100-1000 range (mm/min)
    const int feeds[] = {
        100, 120, 150, 180, 220, 270, 330, 390, 470, 560, 680, 820, 1000
    };
    const int n = (int)(sizeof(feeds) / sizeof(feeds[0]));

    const double x0 = 10.0;  // start X
    const double y0 = 10.0;  // start Y
    const double len = 30.0; // total line length (mm)
    const int s = 1000;      // max power
    const double pitch = len / (n - 1); // line spacing (mm)

    const char *outname = "material_cut_test.gcode";
    FILE *f = fopen(outname, "w");
    if (!f) {
        perror(outname);
        return 1;
    }


    for (int i = 0; i < n; i++) {
        double y = y0 + i * pitch;
        double ax = x0;
        double bx = x0 + len / 3.0;
        double cx = x0 + 2.0 * len / 3.0;
        double dx = x0 + len;
        int feed = feeds[i];

        fprintf(f, "\n; Line %d/%d: F%d\n", i + 1, n, feed);
        fprintf(f, "G0 X%.3f Y%.3f S0\n", ax, y);
        fprintf(f, "G1 X%.3f Y%.3f S%d F%d\n", dx, y, s, feed); // A -> D
        fprintf(f, "G1 X%.3f Y%.3f\n", bx, y);                  // D -> B
        fprintf(f, "G1 X%.3f Y%.3f\n", cx, y);                  // B -> C
    }


    fclose(f);
    printf("Wrote %s (%d lines)\n", outname, n);
    return 0;
}
