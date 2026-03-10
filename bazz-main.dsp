import("stdfaust.lib");

declare name "bazz- v1";
declare author "Motaz + Codex";
declare version "1.0";

// =====================================================
// Helpers
// =====================================================
clip2(lo, hi, x) = max(lo, min(hi, x));
sgn(x) = (x < 0.0)*(-1.0) + (x >= 0.0)*(1.0);
nanToZero(x) = ba.if((ma.isnan(x) + ma.isinf(x)) > 0.0, 0.0, x);

softclipQ(x) =
  (abs(x) < 1.0)  * (x - (x*x*x)/3.0)
+ (abs(x) >= 1.0) * (sgn(x) * (2.0/3.0));

// Softer drive curve for kick to avoid hard clipping artifacts.
kickSoftClip(x) = y - (y*y*y)*0.22
with {
  y = clip2(-1.0, 1.0, x);
};

expEnvMs(tr, ms) = tr : (max ~ *(coef))
with {
  a    = max(1.0, ms * 0.001 * ma.SR);
  coef = exp(-1.0 / a);
};

onePole(c) = (1.0 - c) * _ : (+ ~ *(c));

// Windowed multi-band analyzer used by the analyzer overlays.
anEnable   = checkbox("bazz-/v:[4]Master/v:Analyzer/Enable[style:button][init:1]") : si.smoo;
anWindowMs = hslider("bazz-/v:[4]Master/v:Analyzer/WindowMs[unit:ms]", 120.0, 20.0, 1200.0, 1.0) : si.smoo;
anWinPole  = exp(-1.0 / max(1.0, anWindowMs * 0.001 * ma.SR));
anBinCount = 10;
anFreqMin  = 50.0;
anFreqMax  = 12000.0;

anBinFreq(i) = anFreqMin * pow((anFreqMax / anFreqMin), float(i) / float(anBinCount - 1));

analyzerBandDb(i, sig) = db
with {
  x = sig * anEnable;
  fc = anBinFreq(i);
  fl = max(20.0, fc * 0.70);
  fh = min(20000.0, fc * 1.45);
  band = x : fi.highpass(1, fl) : fi.lowpass(1, fh);
  pwr  = band * band;
  pwrW = pwr : onePole(anWinPole);
  rms  = sqrt(max(1e-12, pwrW));
  db   = ba.linear2db(rms);
};

analyzerKickTap(sig) = par(i, anBinCount, analyzerBandDb(i, sig) : hbargraph("bazz-/v:[5]Analyzer/v:[0]Kick/h:Spectrum/Band%2i[dB]", -80.0, 12.0)) :> _;
analyzerHCloTap(sig) = par(i, anBinCount, analyzerBandDb(i, sig) : hbargraph("bazz-/v:[5]Analyzer/v:[1]HatClosed/h:Spectrum/Band%2i[dB]", -80.0, 12.0)) :> _;
analyzerHOpnTap(sig) = par(i, anBinCount, analyzerBandDb(i, sig) : hbargraph("bazz-/v:[5]Analyzer/v:[2]HatOpen/h:Spectrum/Band%2i[dB]", -80.0, 12.0)) :> _;
analyzerBubbTap(sig) = par(i, anBinCount, analyzerBandDb(i, sig) : hbargraph("bazz-/v:[5]Analyzer/v:[3]Bubble/h:Spectrum/Band%2i[dB]", -80.0, 12.0)) :> _;
analyzerCrikTap(sig) = par(i, anBinCount, analyzerBandDb(i, sig) : hbargraph("bazz-/v:[5]Analyzer/v:[4]Cricket/h:Spectrum/Band%2i[dB]", -80.0, 12.0)) :> _;
analyzerBirdTap(sig) = par(i, anBinCount, analyzerBandDb(i, sig) : hbargraph("bazz-/v:[5]Analyzer/v:[5]Bird/h:Spectrum/Band%2i[dB]", -80.0, 12.0)) :> _;
analyzerVocaTap(sig) = par(i, anBinCount, analyzerBandDb(i, sig) : hbargraph("bazz-/v:[5]Analyzer/v:[6]Vocal/h:Spectrum/Band%2i[dB]", -80.0, 12.0)) :> _;
analyzerSubBTap(sig) = par(i, anBinCount, analyzerBandDb(i, sig) : hbargraph("bazz-/v:[5]Analyzer/v:[7]SubBass/h:Spectrum/Band%2i[dB]", -80.0, 12.0)) :> _;
analyzerCatSTap(sig) = par(i, anBinCount, analyzerBandDb(i, sig) : hbargraph("bazz-/v:[5]Analyzer/v:[8]CatSub/h:Spectrum/Band%2i[dB]", -80.0, 12.0)) :> _;

// =====================================================
// Transport (global, sample-accurate)
// =====================================================
play = checkbox("/bazz-/v:[0]Transport/Play[init:1]");
bpm  = hslider("/bazz-/v:[0]Transport/BPM[unit:BPM]", 138, 20, 260, 1) : si.smoo;

seqHz  = ((bpm/60.0)/4.0) * play;
barPhas = os.phasor(1.0, seqHz);
stepIdxRaw = int(barPhas * 16.0);
stepIdx = clip2(0, 15, stepIdxRaw);
tickRaw = (stepIdx != (stepIdx@1));
tick    = tickRaw;

stepLed = stepIdx : hbargraph("bazz-/v:[0]Transport/StepIdx[style:led]", 0, 15);

// =====================================================
// Track16: pattern + velocity + accent + CV (per-step)
// =====================================================
track16(stpIn, tickIn) = (fire, velSH, accSH, cvSH)
with {
  en = checkbox("h:Track/Enable[style:button][init:1]");

  gates = par(i, 16, checkbox("h:Track/h:Gate/Step %2i[style:button]"));
  vels  = par(i, 16, hslider("h:Track/h:Velocity/Step %2i", 1.0, 0.0, 1.0, 0.001));
  accs  = par(i, 16, hslider("h:Track/h:Accent/Step %2i", 0.0, 0.0, 1.0, 0.001));
  cvs   = par(i, 16, hslider("h:Track/h:CV/Step %2i", 0.0, -1.0, 1.0, 0.001));

  stepOn = en * (gates : ba.selectn(16, stpIn));
  fire   = tickIn * stepOn;

  velRaw = vels : ba.selectn(16, stpIn);
  accRaw = accs : ba.selectn(16, stpIn);
  cvRaw  = cvs  : ba.selectn(16, stpIn);

  velSH = velRaw : ba.sAndH(fire);
  accSH = accRaw : ba.sAndH(fire);
  cvSH  = cvRaw  : ba.sAndH(fire);
};

// =====================================================
// Instruments (pure DSP functions)
// =====================================================

kickDSP(trig, vel, cv) = out
with {
  f0      = hslider("h:Synth/f0[unit:Hz]", 52, 30, 90, 0.1) : si.smoo;
  fStart  = hslider("h:Synth/fStart[unit:Hz]", 260, 80, 500, 1) : si.smoo;
  dropMs  = hslider("h:Synth/dropMs[unit:ms]", 70, 5, 180, 1) : si.smoo;
  decayMs = hslider("h:Synth/decayMs[unit:ms]", 280, 20, 800, 1) : si.smoo;
  drive   = hslider("h:Synth/drive", 2.2, 0.8, 8.0, 0.01) : si.smoo;
  toneHz  = hslider("h:Synth/toneLP[unit:Hz]", 10000, 1500, 16000, 1) : si.smoo;

  pitchAmt = hslider("h:Synth/cvPitchAmt", 0.22, 0, 1, 0.001) : si.smoo;
  decayAmt = hslider("h:Synth/cvDecayAmt", 0.20, 0, 1, 0.001) : si.smoo;

  clickAmt = hslider("h:Synth/clickAmt", 0.14, 0, 1, 0.001) : si.smoo;
  punchAmt = hslider("h:Synth/punchAmt", 0.48, 0, 1, 0.001) : si.smoo;

  cvF      = (1.0 + cv * pitchAmt) : max(0.4);
  cvDecay  = (1.0 + cv * decayAmt) : max(0.3);

  wrap01(x) = x - int(x);

  pEnv = expEnvMs(trig, dropMs);
  aEnv = expEnvMs(trig, decayMs * cvDecay);
  atkEnv = 1.0 - expEnvMs(trig, 0.6);

  f    = (f0 * cvF) + ((fStart - f0) * pEnv);
  phBody   = os.phasor(1.0, max(20.0, f));
  phBody0  = phBody : ba.sAndH(trig);
  bodyOsc  = sin(2.0 * ma.PI * wrap01(phBody + (1.0 - phBody0)));
  body = bodyOsc * aEnv * atkEnv;

  p2Env   = expEnvMs(trig, max(10.0, decayMs * 0.22));
  p2F     = max(40.0, (f0*2.0) * cvF);
  phP2    = os.phasor(1.0, p2F);
  phP20   = phP2 : ba.sAndH(trig);
  punchOsc= sin(2.0 * ma.PI * wrap01(phP2 + (1.0 - phP20)));
  punch   = punchOsc * p2Env * punchAmt * atkEnv;

  cEnv    = expEnvMs(trig, 7.0);
  click   = (no.noise * cEnv : fi.highpass(2, 1800) : fi.lowpass(2, 10000)) * clickAmt;

  // Cleaner default gain staging to avoid audible hard clipping.
  pre    = (body + punch + click) * (0.22 + 0.50 * vel);
  distIn = pre * (0.34 + 0.22 * drive);
  dist   = kickSoftClip(distIn);
  out    = ((dist : fi.lowpass(2, toneHz)) * 0.88) : fi.dcblocker;
};

subBassDSP(trig, vel, acc, cv) = out
with {
  f0      = hslider("h:v:[2]SYNTH/f0[unit:Hz][scale:log]", 45, 28, 95, 0.1) : si.smoo;
  subBlend  = hslider("h:v:[2]SYNTH/subMix", 0.56, 0, 1, 0.001) : si.smoo;
  decayMs = hslider("h:v:[2]SYNTH/decayMs[unit:ms]", 460, 80, 2200, 1) : si.smoo;
  atkMs   = hslider("h:v:[2]SYNTH/attackMs[unit:ms]", 4.0, 0.5, 30.0, 0.1) : si.smoo;
  glideMs = hslider("h:v:[2]SYNTH/glideMs[unit:ms]", 18.0, 0.0, 180.0, 0.1) : si.smoo;
  drive   = hslider("h:v:[2]SYNTH/drive", 1.85, 0.5, 6.0, 0.01) : si.smoo;
  hp      = hslider("h:v:[2]SYNTH/HP[unit:Hz][scale:log]", 24, 20, 120, 0.1) : si.smoo;
  lp      = hslider("h:v:[2]SYNTH/LP[unit:Hz][scale:log]", 220, 80, 1400, 1) : si.smoo;
  gain    = hslider("h:v:[2]SYNTH/gain", 0.56, 0, 1, 0.001) : si.smoo;
  punch   = hslider("h:v:[2]SYNTH/punch", 0.30, 0, 1, 0.001) : si.smoo;

  cvPitchAmt = hslider("h:v:[2]SYNTH/cvPitchAmt", 0.20, 0, 1, 0.001) : si.smoo;
  cvDecAmt   = hslider("h:v:[2]SYNTH/cvDecayAmt", 0.45, 0, 1, 0.001) : si.smoo;
  cvDriveAmt = hslider("h:v:[2]SYNTH/cvDriveAmt", 0.20, 0, 1, 0.001) : si.smoo;

  wrap01(x) = x - int(x);
  smoothVar(c) = (1.0 - c) * _ : (+ ~ *(c));

  decEff   = (decayMs * (1.0 + cv * cvDecAmt)) : max(60.0) : min(3000.0);
  glideCof = exp(-1.0 / max(1.0, glideMs * 0.001 * ma.SR));

  fTarget = max(22.0, f0 * (1.0 + cv * cvPitchAmt)) : ba.sAndH(trig);
  fGlide  = fTarget : smoothVar(glideCof);

  ph      = os.phasor(1.0, fGlide);
  ph0     = ph : ba.sAndH(trig);
  phR     = wrap01(ph + (1.0 - ph0));

  core    = sin(2.0 * ma.PI * phR);
  sub     = sin(2.0 * ma.PI * wrap01(phR * 0.5));
  harmEnv = expEnvMs(trig, 55.0);
  harm    = sin(2.0 * ma.PI * wrap01(phR * (2.0 + 0.3*acc))) * harmEnv * punch;

  envAtk = 1.0 - expEnvMs(trig, atkMs);
  envDec = expEnvMs(trig, decEff);
  amp    = envAtk * envDec * (0.30 + 0.70 * vel) * (1.0 + 0.16 * acc);

  // Keep sub hot but avoid hard clipping bursts on dense low-end hits.
  rawCore = core * (1.0 - subBlend);
  rawSub  = sub * subBlend;
  rawHarm = harm * (0.32 + 0.20 * acc);
  raw     = (rawCore + rawSub + rawHarm) * amp * 0.82;

  driveEff= (0.45 + 0.30 * drive) * (1.0 + cv * cvDriveAmt * 0.75);
  sat     = kickSoftClip(raw * driveEff);
  tone    = sat : fi.highpass(2, hp) : fi.lowpass(2, lp);

  out = tone * gain * 0.90 : fi.dcblocker;
};

catSubDSP(trig, vel, acc, cv) = out
with {
  f0        = hslider("h:v:[2]SYNTH/f0[unit:Hz][scale:log]", 34, 22, 70, 0.1) : si.smoo;
  decayMs   = hslider("h:v:[2]SYNTH/decayMs[unit:ms]", 760, 120, 2600, 1) : si.smoo;
  atkMs     = hslider("h:v:[2]SYNTH/attackMs[unit:ms]", 9.0, 0.5, 45.0, 0.1) : si.smoo;
  glideMs   = hslider("h:v:[2]SYNTH/glideMs[unit:ms]", 32.0, 0.0, 220.0, 0.1) : si.smoo;
  growlHz   = hslider("h:v:[2]SYNTH/growlHz[unit:Hz]", 28.0, 12.0, 55.0, 0.1) : si.smoo;
  growlAmt  = hslider("h:v:[2]SYNTH/growlAmt", 0.34, 0.0, 1.0, 0.001) : si.smoo;
  flutterHz = hslider("h:v:[2]SYNTH/flutterHz[unit:Hz]", 7.8, 1.0, 24.0, 0.1) : si.smoo;
  flutterAmt= hslider("h:v:[2]SYNTH/flutterAmt", 0.09, 0.0, 0.5, 0.001) : si.smoo;
  bounceAmt = hslider("h:v:[2]SYNTH/bounceAmt", 0.28, 0.0, 1.0, 0.001) : si.smoo;
  bounceHz  = hslider("h:v:[2]SYNTH/bounceHz[unit:Hz]", 4.2, 0.4, 14.0, 0.01) : si.smoo;
  bounceDec = hslider("h:v:[2]SYNTH/bounceDecayMs[unit:ms]", 360.0, 40.0, 1800.0, 1.0) : si.smoo;
  bouncePit = hslider("h:v:[2]SYNTH/bouncePitchAmt", 0.08, 0.0, 0.45, 0.001) : si.smoo;
  bounceCrv = hslider("h:v:[2]SYNTH/bounceCurve", 0.45, 0.0, 1.0, 0.001) : si.smoo;
  drive     = hslider("h:v:[2]SYNTH/drive", 1.95, 0.5, 8.0, 0.01) : si.smoo;
  hp        = hslider("h:v:[2]SYNTH/HP[unit:Hz][scale:log]", 20, 16, 90, 0.1) : si.smoo;
  lp        = hslider("h:v:[2]SYNTH/LP[unit:Hz][scale:log]", 165, 70, 900, 1) : si.smoo;
  gain      = hslider("h:v:[2]SYNTH/gain", 0.58, 0, 1, 0.001) : si.smoo;

  cvPitchAmt = hslider("h:v:[2]SYNTH/cvPitchAmt", 0.16, 0, 1, 0.001) : si.smoo;
  cvDecAmt   = hslider("h:v:[2]SYNTH/cvDecayAmt", 0.35, 0, 1, 0.001) : si.smoo;

  wrap01(x) = x - int(x);
  smoothVar(c) = (1.0 - c) * _ : (+ ~ *(c));

  decEff   = (decayMs * (1.0 + cv * cvDecAmt)) : max(100.0) : min(3200.0);
  glideCof = exp(-1.0 / max(1.0, glideMs * 0.001 * ma.SR));
  fTarget  = max(20.0, f0 * (1.0 + cv * cvPitchAmt)) : ba.sAndH(trig);
  fGlide   = fTarget : smoothVar(glideCof);
  bEnv     = expEnvMs(trig, bounceDec);
  bRaw     = max(0.0, sin(2.0 * ma.PI * bounceHz * ba.time)) * bEnv;
  bShape   = ((1.0 - bounceCrv) * bRaw) + (bounceCrv * sqrt(max(0.0, bRaw)));
  bAmpMod  = 1.0 + bounceAmt * bShape;
  fRun     = max(20.0, fGlide * (1.0 + bouncePit * bShape));

  ph    = os.phasor(1.0, fRun);
  ph0   = ph : ba.sAndH(trig);
  phR   = wrap01(ph + (1.0 - ph0));

  core  = sin(2.0 * ma.PI * phR);
  sub   = sin(2.0 * ma.PI * wrap01(phR * 0.5));
  growl = sin(2.0 * ma.PI * wrap01(phR * 1.5)) * (0.5 + 0.5 * sin(2.0 * ma.PI * growlHz * ba.time));
  rumble= sin(2.0 * ma.PI * flutterHz * ba.time);
  ampMod= 1.0 + rumble * flutterAmt;

  envAtk = 1.0 - expEnvMs(trig, atkMs);
  envDec = expEnvMs(trig, decEff);
  amp    = envAtk * envDec * (0.35 + 0.65 * vel) * (1.0 + 0.10 * acc);

  // CatSub: keep movement but avoid low-end overload clipping.
  rawCore = core * 0.54;
  rawSub  = sub * 0.42;
  rawGrowl= growl * growlAmt * (0.24 + 0.16 * acc);
  raw     = (rawCore + rawSub + rawGrowl) * amp * ampMod * bAmpMod * 0.80;

  driveEff = 0.55 + 0.28 * drive;
  sat      = kickSoftClip(raw * driveEff);
  tone     = sat : fi.highpass(2, hp) : fi.lowpass(2, lp);
  out      = tone * gain * 0.88 : fi.dcblocker;
};

hatClosedDSP(trig, vel, acc, chokeTr, cv) = out
with {
  lvl      = hslider("h:Synth/level", 0.74, 0, 1.2, 0.001) : si.smoo;
  decS     = hslider("h:Synth/decay[s]", 0.055, 0.01, 0.22, 0.001) : si.smoo;
  hp       = hslider("h:Synth/HP[Hz]", 5600, 1800, 11000, 1) : si.smoo;
  lp       = hslider("h:Synth/LP[Hz]", 13200, 5000, 19000, 1) : si.smoo;
  drive    = hslider("h:Synth/drive", 1.6, 0.8, 6.0, 0.01) : si.smoo;
  grit     = hslider("h:Synth/grit", 0.16, 0, 0.8, 0.001) : si.smoo;
  metalMix = hslider("h:Synth/metalMix", 0.46, 0.0, 1.0, 0.001) : si.smoo;
  rootHz   = hslider("h:Synth/rootHz[Hz][scale:log]", 55.0, 35.0, 95.0, 0.1) : si.smoo;

  cvHPAmt  = hslider("h:Synth/cvHPAmt", 0.18, 0, 1, 0.001) : si.smoo;
  cvDecAmt = hslider("h:Synth/cvDecAmt", 0.26, 0, 1, 0.001) : si.smoo;

  hpEff = hp * (1.0 + cv * cvHPAmt) : max(500.0) : min(16000.0);
  decEff= (decS * (1.0 + cv * cvDecAmt)) : max(0.010) : min(0.30);

  env   = expEnvMs(trig, decEff * 1000.0);
  aGain = 1.0 + 0.35 * acc;

  chFall   = expEnvMs(chokeTr, 12.0);
  chokeMul = 1.0 - chFall;

  // Harmonic metallic cluster based on consonant ratios: 1, M3 (5/4), P5 (3/2), 8va.
  clampF(f) = f : max(900.0) : min(16000.0);
  f1 = clampF(rootHz * 64.0);
  f2 = clampF(rootHz * 80.0);
  f3 = clampF(rootHz * 96.0);
  f4 = clampF(rootHz * 128.0);
  f5 = clampF(rootHz * 160.0);
  mRaw = (os.osc(f1) + os.osc(f2)*0.9 + os.osc(f3)*0.8 + os.osc(f4)*0.7 + os.osc(f5)*0.6) * (1.0/4.0);
  m = mRaw : fi.highpass(2, max(1200.0, hpEff * 0.70)) : fi.lowpass(2, lp * 0.95);

  n     = no.noise : fi.highpass(2, hpEff) : fi.lowpass(2, lp);
  nBody = n : fi.lowpass(1, 9800);
  nAir  = n : fi.highpass(1, 8800);

  src  = (nBody * (1.0 - metalMix) + m * metalMix) + nAir * (0.08 + 0.16 * acc);
  sig  = src * env * aGain * chokeMul * (0.34 + 0.66 * vel);
  sat  = (sig * (0.95 + 0.45 * drive)) : ma.tanh;
  tone = sat : fi.lowpass(2, lp);
  air  = (tone : fi.highpass(2, 7600)) * (0.06 + 0.20 * grit);
  out  = (tone + air) * lvl : fi.dcblocker;
};

hatOpenDSP(trig, vel, acc, chokeTr, cv) = out
with {
  lvl   = hslider("h:Synth/level", 0.72, 0, 1.2, 0.001) : si.smoo;
  decS  = hslider("h:Synth/decay[s]", 0.09, 0.02, 0.50, 0.001) : si.smoo;
  hp    = hslider("h:Synth/HP[Hz]", 7000, 1000, 12000, 1) : si.smoo;
  lp    = hslider("h:Synth/LP[Hz]", 14000, 5000, 20000, 1) : si.smoo;
  drive = hslider("h:Synth/drive", 2.5, 0.8, 10.0, 0.01) : si.smoo;

  cvDecAmt = hslider("h:Synth/cvDecAmt", 0.45, 0, 1, 0.001) : si.smoo;
  cvHPAmt  = hslider("h:Synth/cvHPAmt", 0.25, 0, 1, 0.001) : si.smoo;

  decEff = (decS * (1.0 + cv * cvDecAmt)) : max(0.01) : min(0.80);
  hpEff  = hp * (1.0 + cv * cvHPAmt) : max(500.0) : min(16000.0);

  env = expEnvMs(trig, decEff * 1000.0);
  chFall   = expEnvMs(chokeTr, 12.0);
  chokeMul = 1.0 - chFall;

  n = no.noise : fi.highpass(4, hpEff) : fi.lowpass(2, lp);
  sig = n * env * chokeMul * (1.0 + 0.35*acc) * (0.30 + 0.70*vel);

  out = (sig * drive) : softclipQ : *(lvl);
};

bubbleDSP(trig, vel, acc, cv) = out
with {
  freq    = hslider("h:v:[2]SYNTH/freq[style:knob][unit:Hz][scale:log]", 432.0, 150, 2000, 1) : si.smoo;
  gain    = vslider("h:v:[2]SYNTH/gain[style:knob]", 0.324, 0, 1, 0.001) : si.smoo;
  eta     = vslider("h:v:[2]SYNTH/eta[style:knob]", 0.146, 0.0, 0.2, 0.001) : si.smoo;
  dampMul = vslider("h:v:[2]SYNTH/dampMul[style:knob]", 0.475, 0.2, 3.0, 0.001) : si.smoo;
  smooth  = vslider("h:v:[2]SYNTH/smooth[style:knob]", 0.99, 0.8, 0.999, 0.0001) : si.smoo;
  hp      = vslider("h:v:[2]SYNTH/HP[style:knob][unit:Hz][scale:log]", 64.7, 20, 1500, 0.1) : si.smoo;
  lp      = vslider("h:v:[2]SYNTH/LP[style:knob][unit:Hz][scale:log]", 1575.4, 500, 16000, 0.1) : si.smoo;
  drive   = vslider("h:v:[2]SYNTH/drive[style:knob]", 10.0, 0.5, 10.0, 0.01) : si.smoo;
  bufMs   = vslider("h:v:[3]FX/BufferMs[style:knob][unit:ms]", 7.5, 0.0, 120.0, 0.1) : si.smoo;
  bufMix  = vslider("h:v:[3]FX/BufferMix[style:knob]", 0.22, 0.0, 0.85, 0.001) : si.smoo;
  lpPost  = vslider("h:v:[3]FX/PostLP[style:knob][unit:Hz][scale:log]", 5200.0, 400.0, 18000.0, 1.0) : si.smoo;

  plinkSemi  = vslider("h:v:[2]SYNTH/plinkSemi[style:knob][unit:semitones]", 2, 0, 24, 1) : si.smoo;
  plinkDecay = vslider("h:v:[2]SYNTH/plinkDecay[style:knob][unit:s][scale:log]", 0.016, 0.005, 0.3, 0.0001) : si.smoo;

  cvPitchAmt = hslider("h:v:[2]SYNTH/cvPitchAmt", 0.33, 0, 1, 0.001) : si.smoo;
  cvDecAmt   = hslider("h:v:[2]SYNTH/cvDecayAmt", 0.40, 0, 1, 0.001) : si.smoo;

  lfoOn    = checkbox("h:v:[3]LFO/Enable[init:0]");
  lfoWaveS = nentry("h:v:[3]LFO/Wave[style:menu{'Sine':0;'Tri':1;'Saw':2;'Square':3}]", 0, 0, 3, 1);
  lfoRate  = vslider("h:v:[3]LFO/Rate[style:knob][unit:Hz][scale:log]", 1.2, 0.05, 20.0, 0.01) : si.smoo;
  lfoPhase = vslider("h:v:[3]LFO/Phase[style:knob][unit:cycle]", 0.0, 0.0, 1.0, 0.001) : si.smoo;
  lfoDepth = vslider("h:v:[3]LFO/Depth[style:knob]", 0.25, 0, 1, 0.001) : si.smoo;

  wrap01(x) = x - int(x);
  lfoWave(freqHz, phaseCycle, waveSel) = outLfo
  with {
    p    = wrap01(os.phasor(1.0, freqHz) + phaseCycle);
    sine = sin(2.0 * ma.PI * p);
    saw  = 2.0 * p - 1.0;
    tri  = 1.0 - 4.0 * abs(p - 0.5);
    sq   = (p < 0.5) * 1.0 + (p >= 0.5) * (-1.0);
    w = int(waveSel);
    outLfo = (w == 0) * sine + (w == 1) * tri + (w == 2) * saw + (w == 3) * sq;
  };

  smoothVar(c) = (1.0 - c) * _ : (+ ~ *(c));

  bubbleModel(f0i, trigIn, etaIn, dampMulIn, smoothIn) = os.osc(f) * (exp(-damp * time) : smoothVar(sm))
  with {
    f0c   = max(20.0, f0i);
    sm    = min(0.999, max(0.0, smoothIn));
    damp0 = 0.043 * f0c + 0.0014 * (pow(f0c, (3.0/2.0)));
    damp  = max(0.0001, damp0 * max(0.01, dampMulIn));
    sigma = etaIn * damp;
    f     = f0c * (1.0 + sigma * time);
    time  = 0 : (select2(trigIn > trigIn') : +(1)) ~ _ : ba.samp2sec;
  };

  lfo    = lfoWave(lfoRate, lfoPhase, lfoWaveS);
  lfoMul = 1.0 + lfoOn * lfoDepth * lfo;

  fBase = max(60.0, freq * lfoMul * (1.0 + cv * cvPitchAmt));
  fTrig = fBase : ba.sAndH(trig);

  pEnv   = expEnvMs(trig, plinkDecay * 1000.0);
  pRatio = pow(2.0, (plinkSemi / 12.0) * pEnv);
  fPlink = fTrig * pRatio;

  dampEff = dampMul * (1.0 + cv * cvDecAmt) : max(0.2) : min(3.0);

  core = bubbleModel(fPlink, trig, eta, dampEff, smooth);
  tone = core : fi.highpass(2, hp) : fi.lowpass(2, lp);
  sat  = (tone * drive) : ma.tanh;
  bufMaxSamp = 8192.0;
  bufSamp = (bufMs * ma.SR * 0.001) : max(0.0) : min(bufMaxSamp - 2.0);
  // Smooth delay line as short buffer to keep Bubble tail stable in real-time.
  bufTap = sat : de.sdelay(8192, 256, bufSamp);
  bufOut = sat * (1.0 - bufMix) + bufTap * bufMix;
  postLP = bufOut : fi.lowpass(2, lpPost);

  out = postLP * gain * (1.0 + 0.30 * acc) * (0.30 + 0.70 * vel);
};

cricketDSP(trig, vel, acc, cv) = out
with {
  f1    = hslider("h:v:[2]SYNTH/f1[style:knob][unit:Hz][scale:log]", 5134, 300, 9000, 1) : si.smoo;
  f2    = hslider("h:v:[2]SYNTH/f2[style:knob][unit:Hz][scale:log]", 12342, 600, 18000, 1) : si.smoo;
  gain  = hslider("h:v:[2]SYNTH/gain[style:knob]", 0.35, 0, 1, 0.001) : si.smoo;
  decMs = hslider("h:v:[2]SYNTH/decayMs[unit:ms]", 180, 20, 1200, 1) : si.smoo;
  hp    = hslider("h:v:[2]SYNTH/HP[style:knob][unit:Hz][scale:log]", 800, 80, 6000, 0.1) : si.smoo;
  lp    = hslider("h:v:[2]SYNTH/LP[style:knob][unit:Hz][scale:log]", 12000, 1500, 18000, 1) : si.smoo;
  drive = hslider("h:v:[2]SYNTH/drive[style:knob]", 1.0, 0.5, 10.0, 0.01) : si.smoo;

  cvPitchAmt = hslider("h:v:[2]SYNTH/cvPitchAmt", 0.25, 0, 1, 0.001) : si.smoo;
  cvDecAmt   = hslider("h:v:[2]SYNTH/cvDecayAmt", 0.45, 0, 1, 0.001) : si.smoo;

  lfoOn    = checkbox("h:v:[3]LFO/Enable[init:0]");
  lfoWave  = nentry("h:v:[3]LFO/Wave[style:menu{'Sine':0;'Tri':1;'Saw':2;'Square':3}]", 0, 0, 3, 1);
  lfoRate  = vslider("h:v:[3]LFO/Rate[style:knob][unit:Hz][scale:log]", 0.6, 0.05, 20.0, 0.01) : si.smoo;
  lfoPhase = vslider("h:v:[3]LFO/Phase[style:knob][unit:cycle]", 0.0, 0.0, 1.0, 0.001) : si.smoo;
  lfoDepth = vslider("h:v:[3]LFO/Depth[style:knob]", 0.10, 0, 1, 0.001) : si.smoo;

  lfoWrap(x) = x - int(x);
  lfoSig = lfoOut
  with {
    p    = lfoWrap(os.phasor(1.0, lfoRate) + lfoPhase);
    sine = sin(2.0 * ma.PI * p);
    saw  = 2.0 * p - 1.0;
    tri  = 1.0 - 4.0 * abs(p - 0.5);
    sq   = (p < 0.5) * 1.0 + (p >= 0.5) * (-1.0);

    w = int(lfoWave);
    lfoOut = (w == 0) * sine + (w == 1) * tri + (w == 2) * saw + (w == 3) * sq;
  };

  lfoMul = 1.0 + lfoOn * lfoDepth * lfoSig;
  f1Eff = max(60.0, f1 * (1.0 + cv * cvPitchAmt) * lfoMul);
  f2Eff = max(60.0, f2 * (1.0 + cv * cvPitchAmt) * lfoMul);
  f1t = f1Eff : ba.sAndH(trig);
  f2t = f2Eff : ba.sAndH(trig);
  dEff= (decMs * (1.0 + cv * cvDecAmt)) : max(20.0);

  wrapC(s) = s - int(s);
  normsinC(s) = sin(2.0 * ma.PI * s);
  phasorC(f) = os.phasor(1.0, f);
  stretchC(ms) = ba.countdown(ma.SR * ms / 1000.0) : >(0);

  cricketCore(fa, fb, trIn) =
    s1 : *(44) <: ((aa.clip(0, 1.0) : wrapC), (aa.clip(1.0, 4.0) : wrapC)) :> (+)
       : normsinC : aa.clip(0.0, 1.0) : *(s2) : *(0.3) : *(e)
  with {
    fRate = 0.8;
    sigPh = phasorC(fRate);
    phase = sigPh : ba.sAndH(trIn);
    s1    = wrapC(sigPh + (1.0 - phase));
    s2    = (os.osc(fa) + os.osc(fb)) : *(no.lfnoise(500));
    // Match old "cricket" behavior: long chirp gate by default (about 1250 ms),
    // scaled by decMs/cv so clock retriggers don't feel like hard cuts.
    eMs   = ((1000.0 / fRate) * (dEff / 180.0)) : max(120.0) : min(2500.0);
    e     = trIn : stretchC(eMs);
  };

  core = cricketCore(f1t, f2t, trig);
  tone = core : fi.highpass(2, hp) : fi.lowpass(2, lp);
  sat  = (tone * drive) : ma.tanh;
  out  = sat * gain * (1.0 + 0.25 * acc) * (0.30 + 0.70 * vel);
};

birdDSP(trig, vel, acc, cv) = out
with {
  fc     = hslider("h:Synth/fc[unit:Hz]", 2100, 200, 8000, 1) : si.smoo;
  fm     = hslider("h:Synth/fm[unit:Hz]", 8, 0.5, 4000, 0.1) : si.smoo;
  beta   = hslider("h:Synth/beta", 8.0, 0, 100, 0.01) : si.smoo;
  alphaS = hslider("h:Synth/decay[s]", 0.26, 0.02, 2.5, 0.001) : si.smoo;
  hp     = hslider("h:Synth/HP[unit:Hz]", 40, 20, 3000, 1) : si.smoo;
  lp     = hslider("h:Synth/LP[unit:Hz]", 12000, 1000, 20000, 1) : si.smoo;
  lpKeyAmt = hslider("h:Synth/LPKeyAmt", 0.35, 0.0, 1.0, 0.001) : si.smoo;
  drive  = hslider("h:Synth/drive", 1.0, 0.5, 4.0, 0.001) : si.smoo;

  cvPitchAmt = hslider("h:Synth/cvPitchAmt", 0.30, 0, 1, 0.001) : si.smoo;
  cvBetaAmt  = hslider("h:Synth/cvBetaAmt", 0.35, 0, 1, 0.001) : si.smoo;

  revOn   = checkbox("h:v:[3]FX/ReverbOn[style:button][init:0]") : si.smoo;
  revMix  = hslider("h:v:[3]FX/ReverbMix", 0.22, 0.0, 1.0, 0.001) : si.smoo;
  revRoom = hslider("h:v:[3]FX/ReverbRoom", 0.78, 0.2, 0.98, 0.001) : si.smoo;
  revDamp = hslider("h:v:[3]FX/ReverbDamp", 0.35, 0.0, 0.99, 0.001) : si.smoo;

  fct = (fc * (1.0 + cv * cvPitchAmt) : max(60.0)) : ba.sAndH(trig);
  bEt = (beta * (1.0 + cv * cvBetaAmt) : max(0.0)) : ba.sAndH(trig);
  lpEff = (lp * pow(2.0, cv * lpKeyAmt * 2.0) : max(400.0) : min(20000.0)) : ba.sAndH(trig);

  phaseC = os.phasor(1.0, fct) * (2.0*ma.PI);
  phaseM = os.phasor(1.0, fm ) * (2.0*ma.PI);
  core   = sin(phaseC + bEt * sin(phaseM));

  env    = expEnvMs(trig, alphaS*1000.0);
  sig    = core * env * (1.0 + 0.3*acc) * (0.35 + 0.65*vel);
  dry    = (sig : fi.highpass(2, hp) : fi.lowpass(2, lpEff) : *(drive)) : ma.tanh;
  // Keep reverb always running so internal delay buffers stay warm for RT stability.
  // Trim send/return to avoid uncomfortable peaks when enabling reverb at high levels.
  wetIn  = dry * 0.58;
  wetRaw = wetIn : re.mono_freeverb(revRoom, 0.5, revDamp, 23);
  wet    = wetRaw * 0.68;
  mixAmt = (revOn * revMix) : si.smoo;
  out    = dry * (1.0 - mixAmt) + wet * mixAmt;
};

vocalDSP(keyFreq, keyGate, xCtrl, vowelCtrl, vibratoCtrl) = out
with {
  gain     = hslider("h:Synth/gain", 0.25, 0, 1, 0.01) : si.smoo;
  vibRate  = hslider("h:Synth/vibRate[Hz]", 6.0, 0.1, 12.0, 0.01) : si.smoo;

  baseFreq = max(40.0, keyFreq * (0.5 + 0.5*xCtrl));
  voiceF   = baseFreq * (os.osc(vibRate) * vibratoCtrl + 1.0);

  core     = pm.SFFormantModelBP(1, vowelCtrl, 0, voiceF, gain);
  env      = keyGate : si.smoo;
  out      = core * env;
};

// =====================================================
// Track instances + routing
// =====================================================
kickSeq = vgroup("bazz-/v:[1]Sequencer/v:[0]Kick", track16(stepIdx, tick));
hcoSeq  = vgroup("bazz-/v:[1]Sequencer/v:[1]HatClosed", track16(stepIdx, tick));
hopSeq  = vgroup("bazz-/v:[1]Sequencer/v:[2]HatOpen", track16(stepIdx, tick));
bubSeq  = vgroup("bazz-/v:[1]Sequencer/v:[3]Bubble", track16(stepIdx, tick));
criSeq  = vgroup("bazz-/v:[1]Sequencer/v:[4]Cricket", track16(stepIdx, tick));
birSeq  = vgroup("bazz-/v:[1]Sequencer/v:[5]Bird", track16(stepIdx, tick));
subSeq  = vgroup("bazz-/v:[1]Sequencer/v:[6]SubBass", track16(stepIdx, tick));
catSeq  = vgroup("bazz-/v:[1]Sequencer/v:[7]CatSub", track16(stepIdx, tick));

// Closed hat chokes open hat (fixed rule)
hatChokeTrig = hcoSeq : _,!,!,!;

kickFireRaw = kickSeq : _,!,!,!;
kickVel  = kickSeq : !,_,!,!;
kickCV   = kickSeq : !,!,!,_;

hcoFireRaw = hcoSeq : _,!,!,!;
hcoVel  = hcoSeq : !,_,!,!;
hcoAcc  = hcoSeq : !,!,_,!;
hcoCV   = hcoSeq : !,!,!,_;

hopFireRaw = hopSeq : _,!,!,!;
hopVel  = hopSeq : !,_,!,!;
hopAcc  = hopSeq : !,!,_,!;
hopCV   = hopSeq : !,!,!,_;

bubFireRaw = bubSeq : _,!,!,!;
bubVel  = bubSeq : !,_,!,!;
bubAcc  = bubSeq : !,!,_,!;
bubCV   = bubSeq : !,!,!,_;

criFireRaw = criSeq : _,!,!,!;
criVel  = criSeq : !,_,!,!;
criAcc  = criSeq : !,!,_,!;
criCV   = criSeq : !,!,!,_;

birFireRaw = birSeq : _,!,!,!;
birVel  = birSeq : !,_,!,!;
birAcc  = birSeq : !,!,_,!;
birCV   = birSeq : !,!,!,_;

subFireRaw = subSeq : _,!,!,!;
subVel  = subSeq : !,_,!,!;
subAcc  = subSeq : !,!,_,!;
subCV   = subSeq : !,!,!,_;

catFireRaw = catSeq : _,!,!,!;
catVel  = catSeq : !,_,!,!;
catAcc  = catSeq : !,!,_,!;
catCV   = catSeq : !,!,!,_;

kickFire = kickFireRaw;
hcoFire  = hcoFireRaw;
hopFire  = hopFireRaw;
bubFire  = bubFireRaw;
criFire  = criFireRaw;
birFire  = birFireRaw;
subFire  = subFireRaw;
catFire  = catFireRaw;

kickVoice = vgroup("bazz-/v:[2]Instruments/v:[0]Kick", kickDSP);
hcoVoice(tr,vl,ac,cv) = hatClosedDSP(tr,vl,ac,0.0,cv);
hcoVoiceG = vgroup("bazz-/v:[2]Instruments/v:[1]HatClosed", hcoVoice);
hopVoice = vgroup("bazz-/v:[2]Instruments/v:[2]HatOpen", hatOpenDSP);
bubVoice = vgroup("bazz-/v:[2]Instruments/v:[3]Bubble", bubbleDSP);
criVoice = vgroup("bazz-/v:[2]Instruments/v:[4]Cricket", cricketDSP);
birVoice = vgroup("bazz-/v:[2]Instruments/v:[5]Bird", birdDSP);
subVoice = vgroup("bazz-/v:[2]Instruments/v:[7]SubBass", subBassDSP);
catVoice = vgroup("bazz-/v:[2]Instruments/v:[8]CatSub", catSubDSP);

kickSigRaw = kickFire, kickVel, kickCV : kickVoice;
kickSigPost = kickSigRaw;
kickAnaTap  = analyzerKickTap(kickSigPost);
kickFireDbg = kickFire : si.smooth(0.9999) : hbargraph("bazz-/v:[5]Analyzer/v:[0]Kick/h:Fire", 0.0, 1.0);
kickLvlDbg  = (abs(kickSigPost) : si.smooth(0.9999) + 1e-9) : ba.linear2db : hbargraph("bazz-/v:[5]Analyzer/v:[0]Kick/h:Level[dB]", -90.0, 6.0);
kickSig     = kickSigPost + kickAnaTap * 1e-12 + kickFireDbg * 1e-12 + kickLvlDbg * 1e-12;
hcoSigRaw  = hcoFire, hcoVel, hcoAcc, hcoCV : hcoVoiceG;
hcoSigPost = hcoSigRaw;
hcoAnaTap  = analyzerHCloTap(hcoSigPost);
hcoSig     = hcoSigPost + hcoAnaTap * 1e-12;
hopSigRaw  = hopFire, hopVel, hopAcc, hatChokeTrig, hopCV : hopVoice;
hopSigPost = hopSigRaw;
hopAnaTap  = analyzerHOpnTap(hopSigPost);
hopSig     = hopSigPost + hopAnaTap * 1e-12;
bubSigVoice = bubFire, bubVel, bubAcc, bubCV : bubVoice;
bubTight = hslider("bazz-/v:[2]Instruments/v:[3]Bubble/h:Performance/SeqTight", 0.90, 0.30, 1.60, 0.01) : si.smoo;
bubStepMs = ((60000.0 / max(20.0, bpm)) / 4.0) * bubTight;
bubSeqEnv = expEnvMs(bubFire, bubStepMs);
bubSigRaw  = bubSigVoice * bubSeqEnv;
bubSigPost = bubSigRaw;
bubAnaTap  = analyzerBubbTap(bubSigPost);
bubSig     = bubSigPost + bubAnaTap * 1e-12;
criSigRaw  = criFire, criVel, criAcc, criCV : criVoice;
criSigPost = criSigRaw;
criAnaTap  = analyzerCrikTap(criSigPost);
criSig     = criSigPost + criAnaTap * 1e-12;
birSigRaw  = birFire, birVel, birAcc, birCV : birVoice;
birSigPost = birSigRaw;
birAnaTap  = analyzerBirdTap(birSigPost);
birSig     = birSigPost + birAnaTap * 1e-12;
subSigRaw  = subFire, subVel, subAcc, subCV : subVoice;
subSigPost = subSigRaw;
subAnaTap  = analyzerSubBTap(subSigPost);
subSig     = subSigPost + subAnaTap * 1e-12;
catSigRaw  = catFire, catVel, catAcc, catCV : catVoice;
catSigPost = catSigRaw;
catAnaTap  = analyzerCatSTap(catSigPost);
catSig     = catSigPost + catAnaTap * 1e-12;

// Keep kick transient clear by briefly ducking low-end voices on kick hits.
bassDuckAmt = hslider("bazz-/v:[4]Master/BassDuckAmt", 0.34, 0.0, 1.0, 0.001) : si.smoo;
bassDuckMs  = hslider("bazz-/v:[4]Master/BassDuckReleaseMs[unit:ms]", 150.0, 20.0, 420.0, 1.0) : si.smoo;
bassDuckEnv = expEnvMs(kickFire, bassDuckMs);
bassDuckMul = 1.0 - bassDuckAmt * bassDuckEnv;
subDucked   = subSig * bassDuckMul;
catDucked   = catSig * bassDuckMul;

// Vocal as piano-like live lane (no step sequencer)
vKeyFreq  = hslider("bazz-/v:[2]Instruments/v:[6]Vocal/h:Performance/KeyFreq[unit:Hz]", 220, 40, 1200, 0.1) : si.smoo;
vKeyGate  = button("bazz-/v:[2]Instruments/v:[6]Vocal/h:Performance/KeyGate");
vX        = hslider("bazz-/v:[2]Instruments/v:[6]Vocal/h:Performance/X", 0.5, 0, 1, 0.01) : si.smoo;
vVowel    = hslider("bazz-/v:[2]Instruments/v:[6]Vocal/h:Performance/Vowel", 2.0, 0, 4, 0.01) : si.smoo;
vVibrato  = hslider("bazz-/v:[2]Instruments/v:[6]Vocal/h:Performance/Vibrato", 0.05, 0, 0.1, 0.01) : si.smoo;
vocalSigRaw  = vgroup("bazz-/v:[2]Instruments/v:[6]Vocal", vocalDSP(vKeyFreq, vKeyGate, vX, vVowel, vVibrato));
vocalSigPost = vocalSigRaw;
vocalAnaTap  = analyzerVocaTap(vocalSigPost);
vocalSig     = vocalSigPost + vocalAnaTap * 1e-12;

// =====================================================
// Mixer + Master
// =====================================================
mixDbMin = -60.0;
dbToLinMute(db) = ((db <= (mixDbMin + 1e-6)) * 0.0) + ((db > (mixDbMin + 1e-6)) * ba.db2linear(db));

gKick  = hslider("bazz-/v:[3]Mixer/Kick[dB]",      -7, mixDbMin, -7, 0.1) : dbToLinMute : si.smoo;
gHClo  = hslider("bazz-/v:[3]Mixer/HatClosed[dB]", -11, mixDbMin, -11, 0.1) : dbToLinMute : si.smoo;
gHOpn  = hslider("bazz-/v:[3]Mixer/HatOpen[dB]",  -13, mixDbMin, -13, 0.1) : dbToLinMute : si.smoo;
gBubb  = hslider("bazz-/v:[3]Mixer/Bubble[dB]",   -13, mixDbMin, -13, 0.1) : dbToLinMute : si.smoo;
gCrik  = hslider("bazz-/v:[3]Mixer/Cricket[dB]",   -9, mixDbMin, 12, 0.1) : dbToLinMute : si.smoo;
gBird  = hslider("bazz-/v:[3]Mixer/Bird[dB]",     -13, mixDbMin, -13, 0.1) : dbToLinMute : si.smoo;
gSub   = hslider("bazz-/v:[3]Mixer/SubBass[dB]",   -9, mixDbMin, -7, 0.1) : dbToLinMute : si.smoo;
gCat   = hslider("bazz-/v:[3]Mixer/CatSub[dB]",   -11, mixDbMin, 12, 0.1) : dbToLinMute : si.smoo;
gVocal = hslider("bazz-/v:[3]Mixer/Vocal[dB]",    -10, mixDbMin, 12, 0.1) : dbToLinMute : si.smoo;
gKickDbg = gKick : hbargraph("bazz-/v:[4]Master/h:gKickLin", 0.0, 1.0);
kickMixDbg = (abs(kickSig * gKick) : si.smooth(0.9999) + 1e-9)
  : ba.linear2db
  : hbargraph("bazz-/v:[4]Master/h:KickMix[dB]", -90.0, 6.0);

mainBusRaw =
  nanToZero(kickSig*gKick) +
  nanToZero(hcoSig*gHClo) +
  nanToZero(hopSig*gHOpn) +
  nanToZero(bubSig*gBubb) +
  nanToZero(criSig*gCrik) +
  nanToZero(birSig*gBird) +
  nanToZero(subDucked*gSub) +
  nanToZero(catDucked*gCat) +
  nanToZero(vocalSig*gVocal);
mainBusSafe = nanToZero(mainBusRaw);
mainBusDbg = (abs(mainBusSafe) : si.smooth(0.9999) + 1e-9) : ba.linear2db : hbargraph("bazz-/v:[4]Master/h:MainBus[dB]", -90.0, 6.0);
mainBus = mainBusSafe + gKickDbg * 1e-12 + kickMixDbg * 1e-12 + mainBusDbg * 1e-12;
masterSeq = mainBus;

adcEnable  = checkbox("bazz-/v:[4]Master/v:ADC/Enable[style:button][init:1]") : si.smoo;
adcInGainDb= hslider("bazz-/v:[4]Master/v:ADC/InGain[dB]", 0.0, -24.0, 24.0, 0.1) : si.smoo;
adcHP      = hslider("bazz-/v:[4]Master/v:ADC/HP[unit:Hz][scale:log]", 40.0, 20.0, 300.0, 0.1) : si.smoo;
adcMix     = hslider("bazz-/v:[4]Master/v:ADC/Mix", 0.7, 0.0, 1.0, 0.001) : si.smoo;
adcInGain  = adcInGainDb : ba.db2linear;
adcPath    = + : *(0.5 * adcInGain * adcEnable) : fi.highpass(2, adcHP) : fi.dcblocker;

headroom = hslider("bazz-/v:[4]Master/Headroom[dB]", -12, -24, 0, 0.1) : ba.db2linear : si.smoo;
preDrive = hslider("bazz-/v:[4]Master/Drive", 1.05, 0.5, 3.0, 0.001) : si.smoo;
master   = hslider("bazz-/v:[4]Master/Output", 0.9, 0, 1.2, 0.001) : si.smoo;
audOn    = checkbox("bazz-/v:[4]Master/AudibleFilter[style:button][init:1]");
audHP    = hslider("bazz-/v:[4]Master/AudibleHP[unit:Hz][scale:log]", 25.0, 20.0, 300.0, 0.1) : si.smoo;
audLP    = hslider("bazz-/v:[4]Master/AudibleLP[unit:Hz][scale:log]", 18000.0, 3000.0, 22000.0, 1.0) : si.smoo;
audGainDb= hslider("bazz-/v:[4]Master/AudibleGain[dB]", 0.0, -24.0, 24.0, 0.1) : si.smoo;
audGain  = audGainDb : ba.db2linear;
audAuto  = ((abs(audHP - 25.0) > 0.25) + (abs(audLP - 18000.0) > 40.0) + (abs(audGainDb) > 0.2)) > 0.0;
audEnable= max(audOn, audAuto);

renderMaster(adcMono) = safeOut <: _, _
with {
  masterIn = masterSeq + (adcMono * adcMix);
  masterInLin = abs(masterIn) : si.smooth(0.9999);
  masterInDb  = (masterInLin + 1e-9) : ba.linear2db : hbargraph("bazz-/v:[4]Master/h:InMeter[dB]", -90.0, 6.0);
  mainMono = masterIn * headroom : *(preDrive) : softclipQ : *(0.9) : fi.dcblocker;
  eqMono = mainMono : fi.highpass(2, audHP) : fi.lowpass(2, audLP);
  eqSelMono = ((audEnable * eqMono) + ((1.0 - audEnable) * mainMono));
  postMasterMono = (eqSelMono * master) * audGain;
  postMasterSafe = (postMasterMono * 0.98) : fi.dcblocker;
  outMeterLin = abs(postMasterSafe) : si.smooth(0.9999);
  outMeterDb  = (outMeterLin + 1e-9) : ba.linear2db : hbargraph("bazz-/v:[4]Master/h:OutMeter[dB]", -90.0, 6.0);

  // keep step LED alive on some backends without audible effect
  safeOut = postMasterSafe + stepLed*1e-9 + masterInDb*1e-12 + outMeterDb*1e-12;
};

process = adcPath : renderMaster;
