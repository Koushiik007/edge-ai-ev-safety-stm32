% =========================================================================
% EDGE-AI POWERED SAFETY & PREDICTIVE MAINTENANCE SYSTEM FOR EV INDUSTRIES
% MATLAB 4-PANEL SIMULATION WITH CLEAN WHITE BACKGROUND (300 DPI)
% Sensor: ADXL345 3-Axis MEMS Accelerometer
% =========================================================================

clear; clc; close all;

% Create figure window with clean white background
hFig = figure('Name', 'Multi-Domain Simulation (White Background)', ...
              'Color', 'w', 'Position', [100, 100, 1200, 750]);

%% -------------------------------------------------------------------------
% SUBPLOT 1 (Top-Left): 1024-Point FFT Spectrum (Bearing Fault Analysis)
% -------------------------------------------------------------------------
subplot(2, 2, 1);
fs = 1000;                      % Sampling frequency (Hz)
N = 1024;                       % FFT size
f = linspace(0, 250, N/2);      % Frequency vector (0 to 250 Hz)

% Synthesize baseline noise and fault spectrum
rng(42);                        % For reproducible realistic noise
noise_baseline = -50 + 4*randn(1, length(f));
fault_spectrum = noise_baseline + 8*randn(1, length(f));

% Inject sharp peaks at 28 Hz (RPM) and 82 Hz (Bearing Wear)
[~, idx_28] = min(abs(f - 28));
[~, idx_82] = min(abs(f - 82));
fault_spectrum(idx_28-1:idx_28+1) = [-25, -16, -24];
fault_spectrum(idx_82-1:idx_82+1) = [-20, -4, -18];

% Plot curves
plot(f, fault_spectrum, 'Color', [0.0, 0.45, 0.74], 'LineWidth', 1.5, ...
     'DisplayName', 'Fault Signal (Spike at 82Hz)'); hold on;
plot(f, noise_baseline, '--', 'Color', [0.5, 0.5, 0.5], 'LineWidth', 1.0, ...
     'DisplayName', 'Normal Baseline');

% Annotations for 28 Hz and 82 Hz
text(32, -14, '\leftarrow 28 Hz (RPM)', 'Color', [0.75, 0.55, 0.0], ...
     'FontWeight', 'bold', 'FontSize', 9);
text(86, -4, '\leftarrow 82 Hz (Bearing Wear)', 'Color', [0.85, 0.1, 0.1], ...
     'FontWeight', 'bold', 'FontSize', 9);

title('1024-Point FFT Spectrum (Bearing Fault Analysis)', 'FontSize', 11, 'FontWeight', 'bold', 'Color', 'k');
xlabel('Frequency (Hz)', 'FontSize', 10, 'FontWeight', 'bold', 'Color', 'k');
ylabel('Magnitude (dB)', 'FontSize', 10, 'FontWeight', 'bold', 'Color', 'k');
xlim([0 250]); ylim([-60 10]);
grid on; set(gca, 'Color', 'w', 'XColor', 'k', 'YColor', 'k', 'GridAlpha', 0.25);
legend('Location', 'northeast', 'TextColor', 'k', 'Color', 'w');

%% -------------------------------------------------------------------------
% SUBPLOT 2 (Top-Right): 3-Axis Time-Domain Acceleration (ADXL345 MEMS)
% -------------------------------------------------------------------------
subplot(2, 2, 2);
t = linspace(0, 0.3, 1000);     % Time vector (0 to 0.3 s)

% Synthesize realistic 3-axis vibration signals
vib_x = 0.55*sin(2*pi*82*t) + 0.25*sin(2*pi*28*t) + 0.08*randn(1, length(t));
vib_y = 0.40*sin(2*pi*82*t + pi/4) + 0.15*sin(2*pi*28*t) + 0.06*randn(1, length(t));
vib_z = 0.25*sin(2*pi*82*t + pi/2) + 0.10*sin(2*pi*28*t) + 0.05*randn(1, length(t));

% Plot 3 axes with bright, vivid colors
plot(t, vib_x, 'Color', [0.0, 0.65, 0.3], 'LineWidth', 1.3, 'DisplayName', 'X-Axis'); hold on;
plot(t, vib_y, 'Color', [0.9, 0.65, 0.0], 'LineWidth', 1.3, 'DisplayName', 'Y-Axis');
plot(t, vib_z, 'Color', [0.8, 0.1, 0.6], 'LineWidth', 1.3, 'DisplayName', 'Z-Axis');

title('3-Axis Time-Domain Acceleration (ADXL345 MEMS)', 'FontSize', 11, 'FontWeight', 'bold', 'Color', 'k');
xlabel('Time (s)', 'FontSize', 10, 'FontWeight', 'bold', 'Color', 'k');
ylabel('Acceleration (g)', 'FontSize', 10, 'FontWeight', 'bold', 'Color', 'k');
xlim([0 0.3]); ylim([-1 1]);
grid on; set(gca, 'Color', 'w', 'XColor', 'k', 'YColor', 'k', 'GridAlpha', 0.25);
legend('Location', 'northeast', 'TextColor', 'k', 'Color', 'w');

%% -------------------------------------------------------------------------
% SUBPLOT 3 (Bottom-Left): 3D Resonance Waterfall Spectrogram
% -------------------------------------------------------------------------
subplot(2, 2, 3);
[Freq_mesh, Time_mesh] = meshgrid(linspace(0, 300, 60), linspace(0, 2, 40));

% Gaussian resonance centered around 82 Hz
Intensity = 0.38 * exp(-((Freq_mesh - 82).^2) / (2 * 18^2)) .* (0.7 + 0.3*sin(2*pi*0.8*Time_mesh));
Intensity = Intensity + 0.12 * exp(-((Freq_mesh - 28).^2) / (2 * 10^2));

surf(Freq_mesh, Time_mesh, Intensity, 'EdgeColor', 'none');
colormap(gca, turbo);           % Vibrant colormap
title('3D Resonance Waterfall Spectrogram', 'FontSize', 11, 'FontWeight', 'bold', 'Color', 'k');
xlabel('Frequency (Hz)', 'FontSize', 9, 'FontWeight', 'bold', 'Color', 'k');
ylabel('Time (s)', 'FontSize', 9, 'FontWeight', 'bold', 'Color', 'k');
zlabel('Intensity', 'FontSize', 9, 'FontWeight', 'bold', 'Color', 'k');
xlim([0 300]); ylim([0 2]); zlim([0 0.4]);
view(-35, 30);
grid on; set(gca, 'Color', 'w', 'XColor', 'k', 'YColor', 'k', 'ZColor', 'k', 'GridAlpha', 0.25);

%% -------------------------------------------------------------------------
% SUBPLOT 4 (Bottom-Right): Closed-Loop Gas Dissipation (Exhaust Fan ON)
% -------------------------------------------------------------------------
subplot(2, 2, 4);
t_gas = linspace(0, 50, 500);   % Time vector (0 to 50 s)

% Exponential clearance under active ventilation
gas_active = 2100 * exp(-0.16 * t_gas);

% Unmitigated leak curve
gas_leak = 2000 ./ (1 + exp(-0.18 * (t_gas - 12)));

plot(t_gas, gas_active, 'Color', [0.0, 0.75, 0.45], 'LineWidth', 2.0, ...
     'DisplayName', 'Closed-Loop Mitigation (Fan Active)'); hold on;
plot(t_gas, gas_leak, '--', 'Color', [0.85, 0.2, 0.2], 'LineWidth', 1.8, ...
     'DisplayName', 'Uncontrolled Leak');
yline(1500, '--', 'Color', [0.8, 0.65, 0.0], 'LineWidth', 1.5, ...
      'DisplayName', 'Threshold');

% Callout text for 1500 ppm hazard threshold
text(22, 1600, 'Hazard Threshold (1500 ppm)', 'Color', [0.75, 0.55, 0.0], ...
     'FontWeight', 'bold', 'FontSize', 9);

title('Closed-Loop Gas Dissipation (Exhaust Fan ON)', 'FontSize', 11, 'FontWeight', 'bold', 'Color', 'k');
xlabel('Time (Seconds)', 'FontSize', 10, 'FontWeight', 'bold', 'Color', 'k');
ylabel('Gas Concentration (ppm)', 'FontSize', 10, 'FontWeight', 'bold', 'Color', 'k');
xlim([0 50]); ylim([0 2500]);
grid on; set(gca, 'Color', 'w', 'XColor', 'k', 'YColor', 'k', 'GridAlpha', 0.25);
legend('Location', 'northeast', 'TextColor', 'k', 'Color', 'w');

%% -------------------------------------------------------------------------
% Export as High-Resolution 300 DPI Image for Report
% -------------------------------------------------------------------------
exportgraphics(hFig, 'matlab_simulation_white_bg.png', 'Resolution', 300);
disp('Successfully generated and saved: matlab_simulation_white_bg.png (300 DPI)');
