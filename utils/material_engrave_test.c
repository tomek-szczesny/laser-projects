#include <stdio.h>
#include <stdlib.h>

int main(void) {
    // Columns: power (S), rows: speed (F)
    const int powers[] = { 220, 330, 470, 680, 1000 };
    const int speeds[] = { 1000, 1500, 2200, 3300, 4700, 6800 };
    const int cols = (int)(sizeof(powers) / sizeof(powers[0]));
    const int rows = (int)(sizeof(speeds) / sizeof(speeds[0]));

    const double x0 = 10.0;       // grid origin X (mm)
    const double y0 = 10.0;       // grid origin Y (mm)
    const double side = 5.0;     // square side (mm)
    const double gap = 2.0;       // distance between squares (mm)
    const double fill_pitch = 0.1; // fill line spacing (mm)

    const char *outname = "material_engrave_test.gcode";
    FILE *f = fopen(outname, "w");
    if (!f) {
        perror(outname);
        return 1;
    }

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            double bx = x0 + c * (side + gap);
            double by = y0 + r * (side + gap);
            int s = powers[c];
            int feed = speeds[r];

            fprintf(f, "\n; Row %d/%d (F%d), Col %d/%d (S%d)\n", r + 1, rows, feed, c + 1, cols, s);

            // Outline
            fprintf(f, "G0 X%.3f Y%.3f S0\n", bx, by);
            fprintf(f, "G1 X%.3f Y%.3f S%d F%d\n", bx + side, by, s, feed);
            fprintf(f, "G1 X%.3f Y%.3f\n", bx + side, by + side);
            fprintf(f, "G1 X%.3f Y%.3f\n", bx, by + side);
            fprintf(f, "G1 X%.3f Y%.3f\n", bx, by);

            // Fill: horizontal lines, bottom to top, inset by half fill pitch from outline
            double inset = fill_pitch * 0.5;
            int nlines = (int)((side - 2.0 * inset) / fill_pitch) + 1;
            for (int i = 0; i < nlines; i++) {
                double y = by + inset + i * fill_pitch;
                if (y > by + side - inset) y = by + side - inset;
                double x1 = (i % 2 == 0) ? bx + inset : bx + side - inset;
                double x2 = (i % 2 == 0) ? bx + side - inset : bx + inset;
                fprintf(f, "G0 X%.3f Y%.3f S0\n", x1, y);
                fprintf(f, "G1 X%.3f Y%.3f S%d F%d\n", x2, y, s, feed);
            }
        }
    }

    fclose(f);
    printf("Wrote %s (%dx%d grid)\n", outname, rows, cols);
    return 0;
}
