% =========================================================================
% EDGE-AI POWERED SAFETY & PREDICTIVE MAINTENANCE SYSTEM FOR EV INDUSTRIES
% MATLAB SIGNAL PROCESSING & CLOSED-LOOP SAFETY FSM SIMULATION
% Institution: KCG College of Technology | Lab: ERNET, IIITDM Kancheepuram
% Authors: Ajish Jobert LJ, Harish Pranav U, Koushiik S
% =========================================================================

clear; clc; close all;

%% 1. SIMULATION PARAMETERS & TIMELINE SETUP
fs = 800;                     % ADXL345 Sampling Frequency (Hz)
t_total = 10;                 % Total simulation duration (seconds)
t = 0:(1/fs):(t_total - 1/fs); % Time vector
N = length(t);

window_size = 50;             % 50-sample sliding window for MAD & RMS

%% 2. MULTI-SENSOR SIGNAL SYNTHESIS (REALISTIC INDUSTRIAL DATA)

% --- A. ADXL345 Acceleration Stream (g) ---
% Normal baseline (0 to 4s): < 0.06g vibration
% Unbalanced Bearing Fault (4s to 10s): High vibration spikes > 0.80g
vibration_raw = 0.04 * sin(2*pi*50*t) + 0.01 * randn(1, N);
fault_idx = find(t >= 4.0);
vibration_raw(fault_idx) = vibration_raw(fault_idx) + ...
    0.75 * sin(2*pi*120*t(fault_idx)) + 0.15 * randn(1, length(fault_idx));

% --- B. MQ-2 Gas Concentration Signal (ADC Counts 0-4095) ---
% Normal clean baseline (0 to 3s): ~1.34 ADC
% Gas Breach Leak (3s to 3.5s): Spikes up to 35.0 ADC (> 21.0 ADC threshold)
% Active Air Purging Dissipation (3.5s to 10s): Exponential decay to baseline
gas_adc = 1.34 + 0.2 * randn(1, N);
leak_start = find(t >= 3.0 & t < 3.2);
gas_adc(leak_start) = gas_adc(leak_start) + linspace(0, 32, length(leak_start));

purge_idx = find(t >= 3.2);
gas_adc(purge_idx) = 33.34 * exp(-0.8 * (t(purge_idx) - 3.2)) + 1.34 + 0.2*randn(1, length(purge_idx));

% --- C. ACS712 Current Draw (Amperes) ---
% Normal motor current: ~0.45A
% Motor Overload Event (6s to 10s): Current rises > 0.70A threshold
current_raw = 0.45 + 0.02 * randn(1, N);
overload_idx = find(t >= 6.0);
current_raw(overload_idx) = 0.85 + 0.03 * randn(1, length(overload_idx));

%% 3. TIME-DOMAIN FEATURE EXTRACTION (50-SAMPLE MAD & RMS)
vibration_rms = zeros(1, N);
vibration_mad = zeros(1, N);
vibration_kurtosis = zeros(1, N);

for i = window_size:N
    win = vibration_raw(i-window_size+1 : i);
    vibration_rms(i) = sqrt(mean(win.^2));
    vibration_mad(i) = mean(abs(win - mean(win)));
    vibration_kurtosis(i) = mean((win - mean(win)).^4) / (std(win)^4 + 1e-6);
end

%% 4. AUTONOMOUS SAFETY FSM & RELAY ACTUATION LOGIC
relay_air_purge = zeros(1, N);   % PB14 Air Purge Pump Relay (1 = ON)
relay_exhaust_fan = zeros(1, N); % PB12 Exhaust Fan Relay (1 = ON)
piezo_buzzer = zeros(1, N);      % PB13 Piezo Alarm (1 = ON)
motor_power_state = ones(1, N);  % 1 = Motor Running, 0 = Emergency Trip

for i = 1:N
    % Gas Hazard Check (> 21.0 ADC threshold)
    if gas_adc(i) >= 21.0
        relay_air_purge(i) = 1;   % Actuate Air Purge Pump Motor (PB14)
        relay_exhaust_fan(i) = 1; % Actuate Exhaust Ventilation Fan (PB12)
        piezo_buzzer(i) = 1;      % Sound Piezo Alarm (PB13)
    end
    
    % Mechanical Bearing Fault / Overload Check (> 0.80g or > 0.70A)
    if vibration_rms(i) >= 0.80 || current_raw(i) >= 0.70
        motor_power_state(i) = 0; % Emergency Shutdown Motor Power
        piezo_buzzer(i) = 1;      % Sound Alarm
    end
end

%% 5. PUBLICATION-QUALITY PLOTTING & VISUALIZATION

% --- FIGURE 1: Vibration Signal Processing & Bearing Fault Detection ---
figure('Name', 'Fig 6.1: Time-Domain Vibration & Bearing Fault Analysis', 'Color', 'w');
subplot(3,1,1);
plot(t, vibration_raw, 'b', 'LineWidth', 1.0); hold on;
yline(0.80, 'r--', 'Unbalanced Threshold (0.80g)', 'LineWidth', 1.5);
title('Raw ADXL345 Vibration Acceleration Stream (g)');
ylabel('Acceleration (g)'); grid on; xlim([0 t_total]);

subplot(3,1,2);
plot(t, vibration_rms, 'm', 'LineWidth', 1.5); hold on;
plot(t, vibration_mad, 'g', 'LineWidth', 1.5);
title('Extracted Time-Domain Features (50-Sample Window)');
ylabel('Amplitude'); legend('RMS Acceleration', 'Moving Abs Dev (MAD)'); grid on; xlim([0 t_total]);

subplot(3,1,3);
plot(t, motor_power_state, 'r', 'LineWidth', 2.0);
title('STM32 Motor Power Relay Interlock State (< 15ms Response)');
xlabel('Time (seconds)'); ylabel('State (1=RUN, 0=TRIP)'); grid on; ylim([-0.2 1.2]); xlim([0 t_total]);

% --- FIGURE 2: MQ-2 Gas Hazard & Active Air Purge Dissipation Kinetics ---
figure('Name', 'Fig 6.2: Gas Breach & Active Air Purge Kinetics', 'Color', 'w');
subplot(2,1,1);
plot(t, gas_adc, 'r', 'LineWidth', 1.8); hold on;
yline(21.0, 'k--', 'Toxic Gas Hazard Threshold (21.0 ADC)', 'LineWidth', 1.5);
title('MQ-2 Toxic Gas Sensor Stream & Closed-Loop Dilution Kinetics');
ylabel('Gas Reading (ADC)'); grid on; xlim([0 t_total]);

subplot(2,1,2);
plot(t, relay_air_purge, 'g', 'LineWidth', 2.0); hold on;
plot(t, piezo_buzzer, 'c--', 'LineWidth', 1.5);
title('Autonomous Safety FSM Relay Actuation (Sub-500ms Trip)');
xlabel('Time (seconds)'); ylabel('Relay State (1=ON, 0=OFF)');
legend('Air Purge Pump (PB14)', 'Piezo Alarm (PB13)'); grid on; ylim([-0.2 1.2]); xlim([0 t_total]);

% --- FIGURE 3: ACS712 Current Sensor Overload Tracking ---
figure('Name', 'ACS712 Current Sensor Overload Performance', 'Color', 'w');
plot(t, current_raw, 'k', 'LineWidth', 1.5); hold on;
yline(0.70, 'r--', 'Overload Current Threshold (0.70A)', 'LineWidth', 1.8);
title('ACS712 Hall-Effect Current Sensor Overload Tracking');
xlabel('Time (seconds)'); ylabel('Current Draw (Amperes)'); grid on; xlim([0 t_total]);

disp('===================================================================');
disp('  MATLAB EDGE-AI SYSTEM SIMULATION EXECUTED SUCCESSFULLY!');
disp('  3 Figures Generated: Vibration, Gas Purge Kinetics, Current Overload');
disp('===================================================================');
