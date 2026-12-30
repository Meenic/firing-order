add("2.0 HDi", "2.0 L 107 hp common-rail diesel, Peugeot 807 MPV", [](EngineSpec& s) {
    s.reductionStart = true; s.coldTurns = 2.1; s.startFast = 55; s.startFlare = 0.08; s.startOpen = 1; s.startLoud = 1.35;
    s.starterDull = 2800;
    s.diesel = true; s.commonRail = true;
    s.cyl = layout(even(4), {0}, {0.25, 0.21, 0.22, 0.26});    // fires 1-3-4-2 into a short cast manifold
    s.litres = 1.997; s.boreStroke = 0.966; s.compression = 17.6; s.rodRatio = 1.65; s.idle = 800; s.redline = 4500; s.inertia = 0.20;
    s.breath = 0.78; s.friction = 1.10; s.evo = 128; s.evc = 372; s.ivo = 348; s.ivc = 580; s.burnVar = 0.04; s.topVar = 0.45;
    s.headerDia = 0.036;
    s.exhaust = {{0.16, 0.045, 2300, 0.82}, {2.0, 0.055, 4800, 0.97}, {0.55, 0.175, 2000, 0.92}, {0.65, 0.054, 5200, 0.97}};
    s.steep = 0.68; s.blown = Blown::Turbo; s.boostBar = 0.90; s.spool = 0.95; s.whistle = 0.55;
    s.inLevel = 0.28; s.mechLevel = 0.45;
    s.exNoise = 0.45; s.intakeHiss = 0.45; s.turboHiss = 0.45;
    s.mass = 1710; s.vmax = 185; s.gears = 5; s.spread = 4.6; s.shiftTime = 0.32;    // 5-speed MPV: tops out near 174 km/h
    s.block = {{740, 1600, 3000}};
    s.grip = 0.60; s.pedalTime = 0.24;         // front-wheel drive MPV
});
