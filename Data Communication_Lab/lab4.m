% Binary Vector
b = [1 0 0 1 1 1 0 0 0 1];
n = length(b);

% Time Vector
t = 0:1/30:1-1/30;
bit_len = length(t);
tb = 0:1/30:n-1/30;

f1 = 1;
f2 = 2;
carrier = sin(2*pi*f1*t);
carrier = carrier / sqrt(sum(carrier.^2));

% Modulation
types = {'ASK', 'FSK', 'PSK'};
demod_bits = zeros(3, n);  % 3 rows: ASK, FSK, PSK
modulated_signals = zeros(3, n*bit_len); % for all 3 types

for type = 1:3
    signal = [];
    
    for i = 1:n
        switch types{type}
            case 'ASK'
                % Amplitude shift keying
                if b(i)==1
                    signal = [signal carrier];
                else
                    signal = [signal zeros(1, bit_len)];
                end
            
            case 'FSK'
                % Use same variable "carrier", redefine inside
                if b(i)==1
                    carrier = sin(2*pi*f2*t);
                else
                    carrier = sin(2*pi*f1*t);
                end
                carrier = carrier / sqrt(sum(carrier.^2));
                signal = [signal carrier];
            
            case 'PSK'
                if b(i)==1
                    signal = [signal carrier];
                else
                    signal = [signal -carrier];
                end
        end
    end
    
    modulated_signals(type,:) = signal;
    
    % Demodulation
    for i = 1:n
        idx = (i-1)*bit_len + 1 : i*bit_len;
        segment = signal(idx);
        
        switch types{type}
            case 'ASK'
                corr = sum(segment .* carrier);
                demod_bits(type,i) = corr > 0.5;
            
            case 'FSK'
                % Correlate with both f1 and f2
                test1 = sin(2*pi*f1*t);
                test2 = sin(2*pi*f2*t);
                test1 = test1 / sqrt(sum(test1.^2));
                test2 = test2 / sqrt(sum(test2.^2));
                corr1 = sum(segment .* test1);
                corr2 = sum(segment .* test2);
                demod_bits(type,i) = corr2 > corr1;
            
            case 'PSK'
                corr = sum(segment .* carrier);
                demod_bits(type,i) = corr > 0;
        end
    end
end

% Plotting
subplot(7,1,1)
stairs(0:n, [b(end) b], 'LineWidth', 1.5)
axis([0 n -0.5 1.5])
title('Message Bits')
grid on
xlabel('Bit Index')
ylabel('Amplitude')

subplot(7,1,2)
plot(tb, modulated_signals(1,:), 'b', 'LineWidth', 1.5)
title('ASK Modulation')
grid on

subplot(7,1,3)
plot(tb, modulated_signals(2,:), 'r', 'LineWidth', 1.5) % Fixed the 6//66/ line
title('FSK Modulation')
grid on

subplot(7,1,4)
plot(tb, modulated_signals(3,:), 'k', 'LineWidth', 1.5)
title('PSK Modulation')
grid on

subplot(7,1,5)
stairs(0:n, [demod_bits(1,:) demod_bits(1,end)], 'b-.', 'LineWidth', 1.5)
title('ASK Demodulation')
axis([0 n -0.5 1.5])
grid on

subplot(7,1,6)
stairs(0:n, [demod_bits(2,:) demod_bits(2,end)], 'r--', 'LineWidth', 1.5)
title('FSK Demodulation')
axis([0 n -0.5 1.5])
grid on

subplot(7,1,7)
stairs(0:n, [demod_bits(3,:) demod_bits(3,end)], 'k:', 'LineWidth', 1.5)
title('PSK Demodulation')
axis([0 n -0.5 1.5])
grid on
xlabel('Bit Index')
ylabel('Amplitude')