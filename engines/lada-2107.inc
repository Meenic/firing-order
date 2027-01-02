add("Lada 2107", "1.5 L carburettor four, chain rattle, whining axle", [](EngineSpec& s) {
    s.reductionStart = true; s.starterGear = 0; s.startFast = 350; s.startFlare = 0.15; s.startOpen = 0.2;
    s.caseLevel = 0.15; s.starterDecay = 20; s.startLoud = 1.6;
    // VAZ-2103: 76 x 80 mm, single overhead cam, 1452 cc. Fires 1-3-4-2, twin downpipe. About 71 hp at 5600 rpm.
    s.cyl = layout(even(4), {0}, {0.42, 0.50, 0.44, 0.52});
    s.litres = 1.452; s.boreStroke = 0.95; s.compression = 8.5; s.idle = 850; s.redline = 6000; s.inertia = 0.12;
    s.breath = 1.10; s.evo = 138; s.evc = 370; s.ivo = 348; s.ivc = 580; s.burnVar = 0.07; s.burnDur = 62;
    s.friction = 1.6;                          // includes the engine-driven fan
    s.headerDia = 0.038;
    // downpipe, front resonator, pipe over the axle, rear silencer, tailpipe
    s.exhaust = {{0.90, 0.048, 5000, 0.96}, {0.35, 0.120, 1200, 0.86}, {1.20, 0.045, 3500, 0.95},
                 {0.50, 0.160, 850, 0.83}, {0.30, 0.038, 4000, 0.95}};
    s.steep = 0.35; s.topRasp = 0.5; s.exNoise = 0.38; s.airHz = 3800;
    s.crackle = 0; s.catalyst = 1;             // it has no catalyst, but this burns the fuel that would pop at the limiter
    s.runnerLen = 0.24; s.plenum = 0.8; s.ductLen = 0.30;
    s.inLevel = 0.26; s.mechLevel = 0.22; s.chatter = 0.015; s.gearWhine = 0.40;     // chain, tappets, whining gearbox and axle
    s.mass = 1105; s.vmax = 156; s.gears = 4; s.spread = 3.67; s.shiftTime = 0.35;    // with driver; tops out near 150 km/h
    s.block = {{900, 2000, 3800}};
    s.grip = 0.65; s.squeal = 0.4;
});
