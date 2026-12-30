add("2.0 HDi", "2.0 L common-rail diesel, smooth torque and turbo hum", [](EngineSpec& s) {
    s.reductionStart = true; s.coldTurns = 2.0; s.startFast = 80; s.startFlare = 0.12; s.startOpen = 1; s.startLoud = 1.4;
    s.diesel = true;
    s.cyl = layout(even(4), {0}, {0.26, 0.21, 0.22, 0.27});    // fires 1-3-4-2 into a compact cast manifold
    s.litres = 1.997; s.boreStroke = 0.966; s.compression = 17.6; s.rodRatio = 1.65; s.idle = 800; s.redline = 4800; s.inertia = 0.16;
    s.breath = 0.86; s.evo = 128; s.evc = 372; s.ivo = 348; s.ivc = 580; s.burnVar = 0.035;
    s.headerDia = 0.038;
    s.exhaust = {{0.18, 0.048, 2500, 0.83}, {2.0, 0.058, 5000, 0.97}, {0.55, 0.175, 2100, 0.92}, {0.65, 0.056, 5400, 0.97}};
    s.steep = 0.72; s.blown = Blown::Turbo; s.boostBar = 1.15; s.spool = 0.82; s.whistle = 1.3;
    s.inLevel = 0.30; s.mechLevel = 0.09;
    s.topVar = 0.45; s.exNoise = 0.55; s.intakeHiss = 0.55; s.turboHiss = 0.85;
    s.mass = 1420; s.vmax = 260; s.gears = 6; s.spread = 5.5; s.shiftTime = 0.24;    // long gears: tops out near 205 km/h
    s.block = {{760, 1650, 3100}};
    s.grip = 0.65;                             // front-wheel drive
});
