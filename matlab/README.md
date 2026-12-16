# MATLAB / Simulink Simulation (`matlab/`)

## Files

- `signal_processing_safety_fsm.m` — Full closed-loop multi-sensor simulation (`800 Hz` `ADXL345` vibration stream, `50`-sample sliding-window RMS/MAD/kurtosis extraction, `MQ-2` ADC `>= 21.0` purge kinetics, `ACS712` `>= 0.70 A` overload tracking, and Safety FSM relay/buzzer trip plots across 3 figures).
- `ev_safety_simulation.m` — 4-panel multi-domain visualization (`300 DPI` PNG export to `matlab_simulation_white_bg.png`):
  1. **1024-Point FFT Spectrum:** Bearing fault analysis (`28 Hz` RPM + `82 Hz` bearing wear harmonic).
  2. **3-Axis Time-Domain Acceleration:** `ADXL345` MEMS `X/Y/Z` vibration waveforms.
  3. **3D Resonance Waterfall Spectrogram:** Frequency–time fault resonance profile.
  4. **Closed-Loop Gas Dissipation:** Active exhaust/purge clearance vs. uncontrolled leak around the `1500 ppm` hazard threshold.
- `build_predictive_maintenance_simulink.m` — Programmatically builds and wires `Predictive_Maintenance_FFT_Model.slx` (`28 Hz` motor + `82 Hz` bearing fault sources -> `Sum` -> `1024`-sample `Buffer` -> `Spectrum Analyzer`, sampled at `1 kHz`).

## Running

- **Closed-loop FSM simulation:** Run `signal_processing_safety_fsm.m` in MATLAB to generate all 3 validation figures.
- **Multi-domain summary figure:** Run `ev_safety_simulation.m` in MATLAB (R2020a+ for `exportgraphics`).
- **Simulink FFT model:** Run `build_predictive_maintenance_simulink.m` in MATLAB with **Simulink** and **DSP System Toolbox** installed to generate and open `Predictive_Maintenance_FFT_Model.slx`.

> Note: `.gitignore` automatically ignores MATLAB autosave and Simulink cache files (`*.asv`, `*.slxc`, `slprj/`).
