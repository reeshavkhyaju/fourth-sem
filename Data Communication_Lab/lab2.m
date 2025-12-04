%% AM and FM modulation and Demodulation
 clc; clear;
 h =50; 
 Fs = 100000;                   % Sampling Frequency
 t = 0:0.000005:0.02;        % Time Vector
 
 %% message Signal
 Am = 14;
 fm = 200;
 ym = Am * cos(2*pi*fm*t);         % Message signal
 
 figure;
 subplot(6, 1, 1);
 plot(t, ym);
 title('Message Signal');
 xlabel('Time (t)');
 ylabel('Amplitude');
 
 %% Carrier Signal
 
 Ac = Am/h;
 fc = 2000;
 yc = Ac*cos(2*pi*fc*t);        % carrier signal for AM
 
 subplot(6, 1, 2);
 plot(t, yc);
 title('Carrier signal (AM)');
 xlabel('Time(t)');
 ylabel('Amplitude');
 
 %% Amplitude Modulation

 y_am = ammod(ym ,fc, Fs, Ac);   %AM modulated Signal

 subplot(6, 1, 3)
 plot(t, y_am);
 title('AM modulated Siganl');
 xlabel('Time(t)');
 ylabel('Amplitude');

 
 %% AM demodulation
 y_dem_am = amdemod(y_am, fc, Fs, Ac);      % AM demodulated Signal
 subplot(6, 1, 4);
 plot(t, y_dem_am);
 title('AM Demodulated Signal');
 xlabel('Time (s)');
 ylabel('Amplitude');
 
 %% Frequency Modulation
kf = 2*pi*500;                 % Frequency sensitivity for FM
y_fm = fmmod(ym, fc, Fs, kf);  % FM Modulated signal

subplot(6, 1, 5);
plot(t, y_fm);
title('FM Modulated Signal');
xlabel('Time (s)');
ylabel('Amplitude');

%% FM Demodulation
y_dem_fm = fmdemod(y_fm, fc, Fs, kf);  % FM Demodulated signal

subplot(6, 1, 6);
plot(t, y_dem_fm);
title('FM Demodulated Signal');
xlabel('Time (s)');
ylabel('Amplitude');