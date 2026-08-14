import math
import wave
import struct
import random

def generate_wav(filename, duration, sample_rate, wave_func, env_func):
    num_samples = int(duration * sample_rate)
    with wave.open(filename, 'w') as wav_file:
        wav_file.setnchannels(1)
        wav_file.setsampwidth(2)
        wav_file.setframerate(sample_rate)
        
        for i in range(num_samples):
            t = i / sample_rate
            sample = wave_func(t) * env_func(t, duration)
            # clamp and pack
            sample = max(-1.0, min(1.0, sample))
            packed_value = struct.pack('<h', int(sample * 32767.0))
            wav_file.writeframesraw(packed_value)

# Place sound: A quick, satisfying thud/click (short decay, low frequency)
def place_wave(t):
    # frequency sweeps down quickly
    freq = 300 * math.exp(-20 * t)
    return math.sin(2 * math.pi * freq * t)

def place_env(t, d):
    return math.exp(-30 * t)

generate_wav('place.wav', 0.15, 44100, place_wave, place_env)

# Clear sound: A satisfying major chord sweep with some noise (explosion)
def clear_wave(t):
    # base frequency goes up slightly
    f1 = 400 * (1 + t)
    f2 = 500 * (1 + t)
    f3 = 600 * (1 + t)
    s1 = math.sin(2 * math.pi * f1 * t)
    s2 = math.sin(2 * math.pi * f2 * t)
    s3 = math.sin(2 * math.pi * f3 * t)
    noise = random.uniform(-1, 1) * math.exp(-10 * t)
    return (s1 + s2 + s3) / 3.0 + noise * 0.5

def clear_env(t, d):
    # fade out
    return math.exp(-3 * t)

generate_wav('clear.wav', 1.0, 44100, clear_wave, clear_env)

print('Generated place.wav and clear.wav')
