add("Trabant 601", "595 cc two-stroke twin, air-cooled, ring-a-ding-ding", [](EngineSpec& s) {
    s.kind = Kind::TwoStroke; s.startOpen = 1;
    // P65/66: 72 x 73 mm, crankpins 180 degrees apart, so it fires twice per turn. 26 hp at 4200 rpm.
    s.cyl = layout(even(2, 360), {0}, {0.22, 0.30});
    s.litres = 0.595; s.boreStroke = 0.986; s.compression = 7.6; s.idle = 850; s.redline = 4500; s.inertia = 0.08;
    s.breath = 1.9; s.walls = 0.5; s.evo = 104; s.ivo = 120; s.burnVar = 0.15; s.burnDur = 56;
    s.friction = 1.0;                          // includes the cooling fan
    s.headerDia = 0.044;
    // front silencer, long pipe, rear silencer, thin tailpipe
    s.exhaust = {{0.35, 0.044, 9000, 0.98}, {0.30, 0.110, 3500, 0.94}, {1.30, 0.038, 8000, 0.97},
                 {0.40, 0.110, 3000, 0.93}, {0.25, 0.032, 9000, 0.98}};
    s.steep = 1.0; s.exNoise = 0.8; s.puffs = 0.5; s.crackle = 0.10;
    s.runnerLen = 0.14; s.plenum = 0.6; s.ductLen = 0.35;
    s.inLevel = 0.40; s.mechLevel = 0.20; s.chatter = 0.02; s.gearWhine = 0.35;
    s.mass = 690; s.vmax = 107; s.gears = 4; s.spread = 3.7; s.shiftTime = 0.40;     // with driver
    s.block = {{1050, 2300, 4200}};
    s.grip = 0.60;                             // front-wheel drive
});
