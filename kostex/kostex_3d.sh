#!/bin/bash
set -euo pipefail

# Generate 3D preview (OpenSCAD + PNG) from kostex parameter output.
# Usage: ./kostex_3d.sh kostex_params.txt

param_file="${1:-}"
if [[ -z "$param_file" || ! -f "$param_file" ]]; then
    echo "Usage: $0 <kostex-output-file>" >&2
    exit 1
fi

line=$(grep -E '^kostex:' "$param_file" | tail -n 1)
if [[ -z "$line" ]]; then
    echo "No kostex parameter line found in $param_file" >&2
    exit 1
fi

get() { echo "$line" | sed -n "s/.* $1=\([^ ]*\).*/\1/p"; }

r_top=$(get r_top)
r_bot=$(get r_bot)
fi_top=$(get fi_top)

if [[ -z "$r_top" || -z "$r_bot" || -z "$fi_top" ]]; then
    echo "Failed to parse parameters from: $line" >&2
    exit 1
fi

cat > kostex.scad <<SCAD
// Kostex 3D reference model - generated from kostex parameters
// Primary inputs
r_top = ${r_top};   // rim radius (mm)
r_bot = ${r_bot};   // base radius (mm)
fi_top = ${fi_top}; // rim latitude (deg)

// Derived geometry
fi_bot = acos(r_bot / r_top * cos(fi_top)); // base latitude (deg)
scale  = r_top / cos(fi_top);                // sphere radius (mm)
L      = scale * (fi_bot - fi_top) * PI / 180; // meridian length (mm)
depth  = scale * (sin(fi_bot) - sin(fi_top));  // bowl depth (mm)
z_top  = scale * sin(fi_top);   // rim (wider, lower latitude)
z_bot  = scale * sin(fi_bot);   // bottom (narrower, higher latitude)
th     = 1.0;                   // material thickness (mm)

echo(str("fi_bot=", fi_bot, " deg, scale=", scale, " mm, L=", L, " mm, depth=", depth, " mm"));

module bourse_zone() {
    difference() {
        intersection() {
            sphere(r = scale, \$fn = 128);
            translate([0, 0, z_top - th])
                cylinder(h = z_bot - z_top + 2 * th, r = scale * 2, \$fn = 64);
        }
        intersection() {
            sphere(r = scale - th, \$fn = 128);
            translate([0, 0, z_top - th * 2])
                cylinder(h = z_bot - z_top + 4 * th, r = scale * 2, \$fn = 64);
        }
    }
}

// Rim up
rotate([180, 0, 0]) translate([0, 0, -(z_top + z_bot) / 2]) {
    color([0.72, 0.52, 0.34])
        bourse_zone();

    // Base disc (1mm thick)
    color([0.55, 0.38, 0.24])
        translate([0, 0, z_bot - th])
            cylinder(h = th, r = r_bot, \$fn = 128);
}
SCAD

echo "Wrote kostex.scad (r_top=$r_top r_bot=$r_bot fi_top=$fi_top)"

if command -v openscad >/dev/null 2>&1; then
    openscad -o kostex_3d.png --imgsize=1200,900 \
        --colorscheme=Tomorrow --projection=p --camera=0,0,0,55,0,25,450 \
        kostex.scad 2>&1 | tail -5 || true
    echo "Wrote kostex_3d.png"
else
    echo "openscad not found, skipping PNG render" >&2
fi
