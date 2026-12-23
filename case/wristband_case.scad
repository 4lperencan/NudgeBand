part = "all";
$fn = 72;

ox = 45;   oy = 35.4;  r = 6;   ri = 3.5;
wall = 2;
floor_t = 1.6;
split = 13;
lid_in = 21;
top = 22.8;
pcb_z = 9.4;
pcb_t = 1.6;

posts = [[17.5, 12.5], [17.5, -12.5], [-17.5, -12.5]];
mic = [-9.5, 3.5];
btn = [-10.4, -11];
sw = [8.5, 11];
motor = [0, 0];

strap_w = 20;
lug_t = 3.8;
bar_y = 22.6;
bar_z = 3.4;

module rr(x, y, rad, h) {
    linear_extrude(h) offset(rad) square([x - 2 * rad, y - 2 * rad], center = true);
}

module shell(x, y, rad, z0, z1, cb, ct) {
    hull() {
        translate([0, 0, z0]) rr(x - 2 * cb, y - 2 * cb, rad - cb, 0.01);
        translate([0, 0, z0 + cb]) rr(x, y, rad, 0.01);
        translate([0, 0, z1 - ct]) rr(x, y, rad, 0.01);
        for (a = [15 : 15 : 90])
            translate([0, 0, z1 - ct + ct * sin(a) - 0.01])
                rr(x - 2.4 * ct * (1 - cos(a)), y - 2.4 * ct * (1 - cos(a)), rad - 1.2 * ct * (1 - cos(a)), 0.01);
    }
}

module body(z0, z1, cb, ct) shell(ox, oy, r, z0, z1, cb, ct);

module usb() {
    translate([-ox / 2 - 1, 3.5, 13.7]) rotate([90, 0, 90]) {
        linear_extrude(4) offset(2.1) square([6, 0.2], center = true);
        linear_extrude(1.8) offset(1) square([11.2, 5.7], center = true);
    }
}

module usb_land(gap) {
    translate([-ox / 2 - 1, -3.7 - gap, split - 2]) cube([4, 14.4 + 2 * gap, 5]);
}

module lug(x) {
    n = 14;
    y0 = oy / 2 - 0.9;
    ye = bar_y + 1.6;
    curve = [for (i = [0 : n]) let (t = i / n) [oy / 2 + t * (ye - oy / 2), 6.2 + 5.6 * pow(1 - t, 2.4)]];
    difference() {
        translate([x - lug_t / 2, 0, 0]) rotate([90, 0, 90]) linear_extrude(lug_t) union() {
            polygon(concat([[y0, 2.2], [y0, 11.8]], curve, [[ye, 0], [oy / 2 - 1, 0]]));
            intersection() {
                translate([bar_y + 0.6, 3.1]) circle(3.25);
                translate([bar_y, 0]) square([5, 6.35]);
            }
        }
        translate([x - sign(x) * (lug_t / 2 + 0.01), bar_y + 0.4, bar_z]) rotate([0, sign(x) * 90, 0]) cylinder(d = 1.3, h = 2);
    }
}

module cable_channel() {
    translate([ox / 2 - wall - 0.5, -3, floor_t]) cube([1.6, 6, 16]);
}

module base() {
    difference() {
        union() {
            body(0, split, 2, 0);
            for (s = [0, 180]) rotate(s) for (x = [-1, 1]) lug(x * (strap_w / 2 + 0.4 + lug_t / 2));
        }
        translate([0, 0, floor_t]) rr(ox - 2 * wall, oy - 2 * wall, ri, 20);
        difference() {
            translate([0, 0, split - 1.2]) rr(ox - wall, oy - wall, r - wall / 2, 3);
            usb_land(0);
        }
        translate([motor[0], motor[1], -1]) cylinder(d = 12.6, h = 5);
        translate([motor[0], motor[1], floor_t - 0.8]) cylinder(d = 15.2, h = 5);
        for (p = posts) translate([p[0], p[1], -1]) {
            cylinder(d = 2.3, h = 20);
            cylinder(d = 4.1, h = 2.6);
        }
        usb();
        cable_channel();
        translate([5, -1.3, floor_t - 0.8]) cube([ox / 2 - wall - 4, 2.6, 2]);
        difference() {
            translate([0, 0, split - 0.5]) rr(ox + 2, oy + 2, r, 1);
            translate([0, 0, split - 1]) rr(ox - 0.7, oy - 0.7, r - 0.35, 3);
        }
    }
    for (p = posts) translate([p[0], p[1], 0]) difference() {
        cylinder(d = 5, h = pcb_z);
        translate([0, 0, -1]) cylinder(d = 2.3, h = 20);
        translate([0, 0, -1]) cylinder(d = 4.1, h = 2.6);
        translate([-p[0] - 21, -p[1] - 10.45, floor_t]) cube([42, 20.9, pcb_z]);
    }
    translate([-17.8, 13, 0]) cylinder(d = 4, h = pcb_z);
    for (s = [-1, 1]) for (y = [-6.5, 6.5]) translate([s * 18.9, y, floor_t + 1.45]) cube([0.9, 4, 3.1], center = true);
}

module waves() {
    for (d = [8.4, 12, 15.6]) for (a = [0, 180]) rotate(a) rotate_extrude(angle = 76, start = -38) translate([d / 2, 0]) square([0.7, 1]);
}

module bezel() {
    intersection() {
        translate([btn[0], btn[1], top - 3.4]) {
            cylinder(d = 13.2, h = 3);
            translate([0, 0, 3]) cylinder(d1 = 13.2, d2 = 12.6, h = 0.4);
        }
        translate([0, 0, split]) rr(ox, oy, r, top - split);
    }
}

module lid() {
    difference() {
        union() {
            difference() {
                union() {
                    body(split, top, 0, 3.4);
                    bezel();
                }
                shell(ox - 2 * wall, oy - 2 * wall, ri, split - 1, lid_in, 0, 2.4);
            }
            difference() {
                translate([0, 0, split - 1.1]) rr(ox - wall - 0.25, oy - wall - 0.25, r - wall / 2, 1.2);
                translate([0, 0, split - 2]) rr(ox - 2 * wall, oy - 2 * wall, ri, 3);
                usb_land(0.15);
            }
            intersection() {
                for (p = posts) translate([p[0], p[1], pcb_z + pcb_t + 0.1]) cylinder(d = 4.6, h = lid_in - pcb_z - pcb_t);
                body(0, top - 0.6, 0, 3.4);
            }
            translate([mic[0], mic[1], lid_in - 2.4]) difference() {
                cylinder(d = 16.6, h = 2.5);
                translate([0, 0, -1]) cylinder(d = 14.4, h = 5);
                translate([-9, -2, -1]) cube([18, 4, 2.2]);
            }
        }
        for (p = posts) translate([p[0], p[1], 0]) cylinder(d = 1.7, h = 19.5);
        translate([mic[0], mic[1], 0]) {
            translate([0, 0, lid_in - 0.5]) cylinder(d = 1.8, h = 5);
            translate([0, 0, top - 0.9]) cylinder(d1 = 1.8, d2 = 4, h = 0.91);
            translate([0, 0, top - 0.4]) waves();
        }
        translate([btn[0], btn[1], lid_in - 1]) cylinder(d = 8.2, h = 5);
        translate([btn[0], btn[1], top - 0.6]) cylinder(d1 = 9.6, d2 = 10.8, h = 0.61);
        translate([sw[0], sw[1], 0]) {
            translate([0, 0, lid_in - 1 + 2]) cube([8.4, 4.4, 5], center = true);
            hull() {
                translate([0, 0, top - 0.8]) linear_extrude(0.01) offset(1) square([9.6, 2.8], center = true);
                translate([0, 0, top]) linear_extrude(0.01) offset(1.8) square([9.6, 2.8], center = true);
            }
        }
        translate([0, 0, top - 0.4]) linear_extrude(1) {
            translate([-3.6, -11]) text("LEARN", size = 2.8, font = "Arial:style=Bold", valign = "center");
            translate([8.5, 5.6]) text("POWER", size = 2.4, font = "Arial:style=Bold", halign = "center", valign = "center");
        }
        usb();
        cable_channel();
    }
}

module button() {
    translate([btn[0], btn[1], 0]) {
        translate([0, 0, 15.4]) cylinder(d = 4, h = 5);
        intersection() {
            union() {
                translate([0, 0, 17.4]) cylinder(d1 = 4, d2 = 9.2, h = 2.61);
                translate([0, 0, 20.0]) cylinder(d = 9.2, h = 0.9);
            }
            translate([-6, -2.6, 17]) cube([12, 9, 5]);
        }
        translate([0, 0, 17.4]) cylinder(d1 = 4, d2 = 7.7, h = 1.86);
        translate([0, 0, 19.25]) cylinder(d = 7.7, h = 2.26);
        difference() {
            translate([0, 0, 21.5]) cylinder(d1 = 7.7, d2 = 6.7, h = 0.6);
            translate([0, 0, 28.1]) sphere(r = 6.4);
        }
    }
}

module slider() {
    translate([sw[0], sw[1], 0]) difference() {
        union() {
            translate([0, 0, 19.575]) cube([10.8, 5.4, 2.55], center = true);
            translate([0, 0, 21.5]) cube([5.8, 3.9, 1.4], center = true);
            for (x = [-1.8, -0.6, 0.6, 1.8]) translate([x, 0, 22.2]) rotate([90, 0, 0]) cylinder(d = 0.8, h = 3.9, center = true, $fn = 20);
        }
        translate([0, 0, 18.975]) cube([2.3, 2.3, 1.55], center = true);
    }
}

module motor_cup() {
    translate([motor[0], motor[1], 0]) difference() {
        union() {
            translate([0, 0, -1.4]) cylinder(d = 12.3, h = 2.5);
            translate([0, 0, -2.2]) cylinder(d1 = 10.7, d2 = 12.3, h = 0.81);
            translate([0, 0, floor_t - 0.75]) cylinder(d = 14.9, h = 0.75);
        }
        translate([0, 0, -1.2]) cylinder(d = 10.4, h = 5);
        translate([4, -1.2, 0.4]) cube([6, 2.4, 4]);
    }
}

if (part == "base" || part == "all") base();
if (part == "lid" || part == "all") lid();
if (part == "button" || part == "all") button();
if (part == "slider" || part == "all") slider();
if (part == "motor_cup" || part == "all") motor_cup();
