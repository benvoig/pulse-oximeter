% Live plot of SpO2 and heart rate streamed from the pulse oximeter
% The Arduino prints one CSV line per valid reading: "SpO2,HR"

% Serial port of the Arduino: run serialportlist() to find yours
% (e.g. "/dev/tty.usbmodem1101" on macOS, "COM3" on Windows)
PORT = "/dev/tty.usbmodem1101";

% Connect to Arduino over serial at specified port and baud rate
s = serialport(PORT, 115200);

% Set the expected line terminator to match what Arduino is printing
configureTerminator(s, "LF");

% Clear any leftover or junk data from the serial buffer
flush(s);

% Define how many data points to keep on the plot 
N = 100;

% Preallocate arrays for SpO2 and heart rate with zeros
SpO2 = zeros(1, N);
HR = zeros(1, N);

% Set up the figure and plot handles
figure;
h1 = plot(SpO2, 'r'); hold on;     % Red line for SpO2
h2 = plot(HR, 'b');                % Blue line for Heart Rate
legend('SpO2', 'Heart Rate');      % Add legend to identify the lines
ylim([50 130]);                    % Set fixed Y-axis limits for clarity
title('Live Plot of SpO_2 and Heart Rate');
xlabel('Sample (most recent 100)');
ylabel('SpO_2 (%) / Heart rate (bpm)');

% Main real-time plotting loop
while true
    % Check if data is available in the serial buffer
    if s.NumBytesAvailable > 0
        % Read a full line from serial 
        line = readline(s);

        % Convert the line to two numeric values (SpO2, Heart Rate)
        values = sscanf(line, '%f,%f');

        % Filter : Only update plot if both values are valid and > 0
        if length(values) == 2 && all(values > 0)
            % Shift the arrays left and append the new values at the end
            SpO2 = [SpO2(2:end), values(1)];
            HR   = [HR(2:end),   values(2)];

            % Update the Y-data of the plots
            set(h1, 'YData', SpO2);
            set(h2, 'YData', HR);

            % Redraw the figure with updated data
            drawnow;
        end
    end
end

