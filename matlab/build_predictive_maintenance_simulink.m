% --- 1. Create a new Simulink model ---
modelName = 'Predictive_Maintenance_FFT_Model';
close_system(modelName, 0);
new_system(modelName);
open_system(modelName);

% --- 2. Add Blocks ---
add_block('simulink/Sources/Sine Wave', [modelName '/Sine_Motor_28Hz'], 'Position', [50, 60, 90, 100]);
add_block('simulink/Sources/Sine Wave', [modelName '/Sine_Bearing_82Hz'], 'Position', [50, 140, 90, 180]);
add_block('simulink/Math Operations/Add', [modelName '/Sum'], 'Position', [140, 100, 170, 140]);
add_block('dspsigops/Buffer', [modelName '/Buffer_1024'], 'Position', [220, 100, 270, 140]);
add_block('dspsnks4/Spectrum Analyzer', [modelName '/Spectrum_Analyzer'], 'Position', [340, 95, 400, 145]);

% --- 3. Configure Block Parameters ---
set_param([modelName '/Sine_Motor_28Hz'], 'Frequency', '2*pi*28', 'SampleTime', '1/1000');
set_param([modelName '/Sine_Bearing_82Hz'], 'Amplitude', '0.6', 'Frequency', '2*pi*82', 'SampleTime', '1/1000');
set_param([modelName '/Buffer_1024'], 'N', '1024');

% --- 4. Connect Wires ---
add_line(modelName, 'Sine_Motor_28Hz/1', 'Sum/1');
add_line(modelName, 'Sine_Bearing_82Hz/1', 'Sum/2');
add_line(modelName, 'Sum/1', 'Buffer_1024/1');
add_line(modelName, 'Buffer_1024/1', 'Spectrum_Analyzer/1');

% --- 5. Save and Run ---
save_system(modelName);
set_param(modelName, 'StopTime', '10');
fprintf('Simulink model created and wired successfully!\n');
