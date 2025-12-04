%% PWM: Pulse Width Modulation
fm = 200;
fc = 1000;
fs = 10000;
t = 0:1/fs:(2/fm-1/fs);

% Message signal
mt = 0.5 + 0.5*sin(2*pi*fm*5*t);

% PWM modulation and demodulation
st = modulate(mt, fc, fs, 'pwm');
t_mod = linspace(0, max(t), length(st)); % New time vector for modulated signal
dt = demod(st, fc, fs, 'pwm');

figure(1);
subplot(3,1,1); plot(t, mt); ylim([0,1.5]);
title('Original Message Signal'); grid on;
subplot(3,1,2); plot(t_mod, st); title('PWM Modulated Signal'); grid on;
subplot(3,1,3); plot(t, dt(1:length(t))); title('PWM Demodulated Signal'); grid on;

%% PPM: Pulse Position Modulation
xm = 0.4*cos(2*pi*fm*t) + 0.5;

% PPM modulation and demodulation
y = modulate(xm, fc, fs, 'ppm');
t_ppm = linspace(0, max(t), length(y)); % New time vector for PPM signal
x = demod(y, fc, fs, 'ppm');

figure(2);
subplot(3,1,1); plot(t, xm); title('Original Message Signal'); grid on;
subplot(3,1,2); plot(t_ppm, y); title('PPM Modulated Signal'); grid on;
subplot(3,1,3); plot(t, x(1:length(t))); title('PPM Demodulated Signal'); grid on;

%% PAM: Pulse Amplitude Modulation
fm = 100;
t_pam = 0:1/fs:4/fm; % New time vector for PAM section
mt = cos(2*pi*fm*t_pam);
ct = 0.5*square(2*pi*fc*t_pam) + 0.5; % Unipolar carrier

% PAM modulation
st = mt.*ct;

% PAM demodulation (synchronous detection)
dt = st.*ct;

% Low-pass filtering
filter_order = 200;
filter = fir1(filter_order, fm/(fs/2), 'low');
original = conv(filter, dt, 'same');

% Adjust length for plotting
plot_length = min(length(t_pam), length(original));
t_plot = t_pam(1:plot_length);
original_plot = original(1:plot_length);

figure(3);
subplot(4,1,1); plot(t_pam, mt); title('Original Message Signal'); grid on;
subplot(4,1,2); plot(t_pam, ct); title('Carrier Signal'); grid on;
subplot(4,1,3); plot(t_pam, st); title('PAM Modulated Signal'); grid on;
subplot(4,1,4); plot(t_plot, original_plot); title('PAM Demodulated Signal'); grid on;