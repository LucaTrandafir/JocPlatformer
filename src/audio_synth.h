#ifndef AUDIO_SYNTH_H
#define AUDIO_SYNTH_H

#include "raylib.h"
#include <cmath>
#include <cstdlib>
#include <vector>

// Helper to create 16-bit mono Wave at 44100Hz
inline Wave CreateMonoWave(int sampleCount) {
    Wave wave = { 0 };
    wave.frameCount = sampleCount;
    wave.sampleRate = 44100;
    wave.sampleSize = 16;
    wave.channels = 1;
    wave.data = malloc(sampleCount * sizeof(short));
    return wave;
}

// Generate Jump sound (upward frequency chirp)
inline Sound GenerateJumpSound() {
    int samples = 44100 * 0.18f; // 180ms
    Wave wave = CreateMonoWave(samples);
    short *data = (short *)wave.data;
    float phase = 0.0f;

    for (int i = 0; i < samples; i++) {
        float t = (float)i / samples;
        float freq = 260.0f + 500.0f * (t * t); // sweeps up
        float env = (1.0f - t); // linear decay
        phase += 2.0f * 3.14159265f * freq / 44100.0f;
        float sample = sinf(phase) * env;
        data[i] = (short)(sample * 16000.0f);
    }

    Sound snd = LoadSoundFromWave(wave);
    UnloadWave(wave);
    return snd;
}

// Generate Gift Pickup Sound (Chime arpeggio: C6 -> E6 -> G6 -> C7)
inline Sound GenerateCollectSound() {
    int samples = 44100 * 0.35f;
    Wave wave = CreateMonoWave(samples);
    short *data = (short *)wave.data;
    float notes[] = { 1046.50f, 1318.51f, 1567.98f, 2093.00f };
    int noteSamples = samples / 4;

    for (int i = 0; i < samples; i++) {
        int noteIdx = i / noteSamples;
        if (noteIdx > 3) noteIdx = 3;
        float freq = notes[noteIdx];
        float tNote = (float)(i % noteSamples) / noteSamples;
        float env = expf(-tNote * 4.5f);
        // Add fundamental + soft octave overtone for bell quality
        float sample = (sinf(2.0f * 3.14159265f * freq * (i / 44100.0f)) * 0.7f +
                        sinf(4.0f * 3.14159265f * freq * (i / 44100.0f)) * 0.3f) * env;
        data[i] = (short)(sample * 18000.0f);
    }

    Sound snd = LoadSoundFromWave(wave);
    UnloadWave(wave);
    return snd;
}

// Generate Stomp on Enemy Sound (crunchy pop)
inline Sound GenerateStompSound() {
    int samples = 44100 * 0.22f;
    Wave wave = CreateMonoWave(samples);
    short *data = (short *)wave.data;
    float phase = 0.0f;

    for (int i = 0; i < samples; i++) {
        float t = (float)i / samples;
        float freq = 380.0f * (1.0f - t * 0.7f);
        phase += 2.0f * 3.14159265f * freq / 44100.0f;
        float noise = ((float)rand() / RAND_MAX * 2.0f - 1.0f) * 0.4f;
        float env = expf(-t * 8.0f);
        float sample = (sinf(phase) * 0.6f + noise) * env;
        data[i] = (short)(sample * 20000.0f);
    }

    Sound snd = LoadSoundFromWave(wave);
    UnloadWave(wave);
    return snd;
}

// Generate Hurt sound (downward buzzing groan)
inline Sound GenerateHurtSound() {
    int samples = 44100 * 0.3f;
    Wave wave = CreateMonoWave(samples);
    short *data = (short *)wave.data;
    float phase = 0.0f;

    for (int i = 0; i < samples; i++) {
        float t = (float)i / samples;
        float freq = 280.0f * (1.0f - t * 0.6f);
        // Square-like wave with tremolo
        phase += 2.0f * 3.14159265f * freq / 44100.0f;
        float tremolo = 0.8f + 0.2f * sinf(2.0f * 3.14159265f * 30.0f * t);
        float sample = (sinf(phase) > 0.0f ? 0.6f : -0.6f) * (1.0f - t) * tremolo;
        data[i] = (short)(sample * 16000.0f);
    }

    Sound snd = LoadSoundFromWave(wave);
    UnloadWave(wave);
    return snd;
}

// Generate Trampoline / Bounce Sound
inline Sound GenerateBounceSound() {
    int samples = 44100 * 0.25f;
    Wave wave = CreateMonoWave(samples);
    short *data = (short *)wave.data;
    float phase = 0.0f;

    for (int i = 0; i < samples; i++) {
        float t = (float)i / samples;
        float freq = 200.0f + 600.0f * sinf(t * 3.14159f);
        phase += 2.0f * 3.14159265f * freq / 44100.0f;
        float env = expf(-t * 5.0f);
        float sample = sinf(phase) * env;
        data[i] = (short)(sample * 18000.0f);
    }

    Sound snd = LoadSoundFromWave(wave);
    UnloadWave(wave);
    return snd;
}

// Generate Win Fanfare (Jingle Bells intro!)
inline Sound GenerateWinSound() {
    int samples = 44100 * 1.8f;
    Wave wave = CreateMonoWave(samples);
    short *data = (short *)wave.data;

    // Melody: E5, E5, E5,  E5, E5, E5,  E5, G5, C5, D5, E5
    struct Note { float f; float dur; };
    Note melody[] = {
        { 659.25f, 0.14f }, { 0.0f, 0.03f },
        { 659.25f, 0.14f }, { 0.0f, 0.03f },
        { 659.25f, 0.26f }, { 0.0f, 0.06f },
        { 659.25f, 0.14f }, { 0.0f, 0.03f },
        { 659.25f, 0.14f }, { 0.0f, 0.03f },
        { 659.25f, 0.26f }, { 0.0f, 0.06f },
        { 659.25f, 0.14f }, { 783.99f, 0.14f },
        { 523.25f, 0.18f }, { 587.33f, 0.12f },
        { 659.25f, 0.40f }
    };
    int noteCount = sizeof(melody) / sizeof(melody[0]);

    int currSample = 0;
    for (int n = 0; n < noteCount && currSample < samples; n++) {
        int durSamples = (int)(melody[n].dur * 44100);
        float freq = melody[n].f;
        for (int i = 0; i < durSamples && currSample < samples; i++, currSample++) {
            if (freq <= 0.0f) {
                data[currSample] = 0;
            } else {
                float tNote = (float)i / durSamples;
                float env = expf(-tNote * 3.0f);
                float sample = (sinf(2.0f * 3.14159265f * freq * (i / 44100.0f)) * 0.75f +
                                sinf(4.0f * 3.14159265f * freq * (i / 44100.0f)) * 0.25f) * env;
                data[currSample] = (short)(sample * 17000.0f);
            }
        }
    }
    // Fill remaining with silence
    for (; currSample < samples; currSample++) data[currSample] = 0;

    Sound snd = LoadSoundFromWave(wave);
    UnloadWave(wave);
    return snd;
}

// Generate Game Over sound
inline Sound GenerateGameOverSound() {
    int samples = 44100 * 1.0f;
    Wave wave = CreateMonoWave(samples);
    short *data = (short *)wave.data;
    float notes[] = { 440.0f, 415.3f, 392.0f, 349.2f };
    int nSamples = samples / 4;

    for (int i = 0; i < samples; i++) {
        int idx = i / nSamples;
        if (idx > 3) idx = 3;
        float freq = notes[idx];
        float t = (float)(i % nSamples) / nSamples;
        float env = 1.0f - t;
        float sample = sinf(2.0f * 3.14159265f * freq * (i / 44100.0f)) * env;
        data[i] = (short)(sample * 16000.0f);
    }

    Sound snd = LoadSoundFromWave(wave);
    UnloadWave(wave);
    return snd;
}

// Background Holiday Music Player
// A pleasant, gentle music box streaming holiday tune: Jingle Bells + We Wish You A Merry Christmas
struct HolidayMusicPlayer {
    AudioStream stream;
    bool active;
    bool muted;
    float masterVolume;
    int currentNoteIndex;
    float noteTimer;
    float phase;
    
    struct NoteEntry {
        float freq;
        float duration;
    };
    std::vector<NoteEntry> track;

    void Init() {
        active = false;
        muted = false;
        masterVolume = 0.35f;
        currentNoteIndex = 0;
        noteTimer = 0.0f;
        phase = 0.0f;

        // Build cheerful festive tune track
        // Jingle Bells refrain
        float E4 = 329.63f, G4 = 392.00f, C4 = 261.63f, D4 = 293.66f, F4 = 349.23f, A4 = 440.00f, B4 = 493.88f;
        float C5 = 523.25f, D5 = 587.33f, E5 = 659.25f, F5 = 698.46f, G5 = 783.99f;
        float R = 0.0f; // rest

        std::vector<NoteEntry> notes = {
            // Jingle Bells
            { E4, 0.22f }, { R, 0.04f }, { E4, 0.22f }, { R, 0.04f }, { E4, 0.44f }, { R, 0.08f },
            { E4, 0.22f }, { R, 0.04f }, { E4, 0.22f }, { R, 0.04f }, { E4, 0.44f }, { R, 0.08f },
            { E4, 0.22f }, { G4, 0.22f }, { C4, 0.30f }, { D4, 0.14f }, { E4, 0.60f }, { R, 0.12f },
            { F4, 0.22f }, { F4, 0.22f }, { F4, 0.30f }, { F4, 0.12f }, { F4, 0.22f }, { E4, 0.22f }, { E4, 0.22f }, { E4, 0.12f },
            { E4, 0.18f }, { D4, 0.18f }, { D4, 0.18f }, { E4, 0.18f }, { D4, 0.36f }, { G4, 0.36f }, { R, 0.12f },

            // Second half of Jingle Bells
            { E4, 0.22f }, { R, 0.04f }, { E4, 0.22f }, { R, 0.04f }, { E4, 0.44f }, { R, 0.08f },
            { E4, 0.22f }, { R, 0.04f }, { E4, 0.22f }, { R, 0.04f }, { E4, 0.44f }, { R, 0.08f },
            { E4, 0.22f }, { G4, 0.22f }, { C4, 0.30f }, { D4, 0.14f }, { E4, 0.60f }, { R, 0.12f },
            { F4, 0.22f }, { F4, 0.22f }, { F4, 0.28f }, { F4, 0.12f }, { F4, 0.22f }, { E4, 0.22f }, { E4, 0.22f },
            { G4, 0.22f }, { G4, 0.22f }, { F4, 0.22f }, { D4, 0.22f }, { C4, 0.65f }, { R, 0.25f },

            // We Wish You A Merry Christmas
            { D4, 0.25f }, { G4, 0.25f }, { G4, 0.14f }, { A4, 0.14f }, { G4, 0.14f }, { F4, 0.14f }, { E4, 0.25f }, { E4, 0.25f },
            { E4, 0.25f }, { A4, 0.25f }, { A4, 0.14f }, { B4, 0.14f }, { A4, 0.14f }, { G4, 0.14f }, { F4, 0.25f }, { D4, 0.25f },
            { D4, 0.25f }, { B4, 0.25f }, { B4, 0.14f }, { C5, 0.14f }, { B4, 0.14f }, { A4, 0.14f }, { G4, 0.25f }, { E4, 0.25f },
            { D4, 0.14f }, { D4, 0.14f }, { E4, 0.25f }, { A4, 0.25f }, { F4, 0.25f }, { G4, 0.65f }, { R, 0.35f }
        };
        track = notes;

        // Init AudioStream: 22050 Hz, 16-bit mono
        stream = LoadAudioStream(22050, 16, 1);
        PlayAudioStream(stream);
        active = true;
    }

    void Update() {
        if (!active) return;
        if (!IsAudioStreamProcessed(stream)) return;

        // 2048 samples per buffer update
        const int bufferSize = 2048;
        short buffer[bufferSize];

        for (int i = 0; i < bufferSize; i++) {
            if (muted || track.empty()) {
                buffer[i] = 0;
                continue;
            }

            NoteEntry current = track[currentNoteIndex];
            float dt = 1.0f / 22050.0f;
            noteTimer += dt;

            if (noteTimer >= current.duration) {
                noteTimer = 0.0f;
                currentNoteIndex = (currentNoteIndex + 1) % track.size();
                current = track[currentNoteIndex];
            }

            if (current.freq <= 0.0f) {
                buffer[i] = 0;
            } else {
                phase += 2.0f * 3.14159265f * current.freq * dt;
                if (phase > 2.0f * 3.14159265f) phase -= 2.0f * 3.14159265f;

                // Warm music box / glockenspiel timbre: fundamental + subtle soft octave + soft third harmonic
                float env = expf(-(noteTimer / current.duration) * 3.2f);
                float s = (sinf(phase) * 0.70f + sinf(phase * 2.0f) * 0.22f + sinf(phase * 3.0f) * 0.08f) * env;
                buffer[i] = (short)(s * masterVolume * 15000.0f);
            }
        }

        UpdateAudioStream(stream, buffer, bufferSize);
    }

    void ToggleMute() {
        muted = !muted;
    }

    void Close() {
        if (active) {
            StopAudioStream(stream);
            UnloadAudioStream(stream);
            active = false;
        }
    }
};

struct GameSounds {
    Sound jump;
    Sound collect;
    Sound stomp;
    Sound hurt;
    Sound bounce;
    Sound win;
    Sound gameOver;
    bool soundMuted;

    void Init() {
        jump = GenerateJumpSound();
        collect = GenerateCollectSound();
        stomp = GenerateStompSound();
        hurt = GenerateHurtSound();
        bounce = GenerateBounceSound();
        win = GenerateWinSound();
        gameOver = GenerateGameOverSound();
        soundMuted = false;
    }

    void Play(Sound snd) {
        if (!soundMuted) PlaySound(snd);
    }

    void Close() {
        UnloadSound(jump);
        UnloadSound(collect);
        UnloadSound(stomp);
        UnloadSound(hurt);
        UnloadSound(bounce);
        UnloadSound(win);
        UnloadSound(gameOver);
    }
};

#endif // AUDIO_SYNTH_H
