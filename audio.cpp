#include "audio.h"
#include <cmath>

struct Note
{
    int sharp;  // +1 or 0 or -1
    int octave; // 0 = 中央
    char pitch; // cdefgab, '\0' = 休止符
    bool operator==(const Note& other) const
        {
            return sharp == other.sharp &&
                   octave == other.octave &&
                   pitch == other.pitch;
        }
    bool start = false;
};

const static Note notes1[] = {
    {0,1,'g'},{0,1,'g'},{0,1,'g'},{0,1,'g'},{0,1,'g'},{0,1,'g'},
    {-1,1,'e'},{-1,1,'e'},{-1,1,'e'},{-1,1,'e'},{0,1,'d'},{0,1,'d'},
    {0,1,'c'},{0,1,'c'},{0,1,'c'},{0,1,'c'},{0,1,'c'},{0,1,'c'},
    {0,0,'\0'},{0,0,'\0'},{0,1,'c'},{0,1,'c'},{0,1,'d'},{0,1,'d'},
    {-1,1,'e'},{-1,1,'e'},{0,1,'c'},{0,1,'c'},{-1,1,'e'},{-1,1,'e'},
    {0,1,'g'},{0,1,'g'},{0,1,'g'},{0,1,'g'},{-1,1,'a'},{-1,1,'a'},
    {0,1,'g'},{0,1,'g'},{0,1,'g'},{0,1,'g'},{0,1,'g'},{0,1,'g'},
    {0,1,'f'},{0,1,'f'},{0,1,'f'},{0,1,'f'},{0,1,'f'},{0,1,'f'},
    {0,1,'f', true},{0,1,'f'},{0,1,'f'},{0,1,'f'},{0,1,'f'},{0,1,'f'},
    {0,1,'d'},{0,1,'d'},{0,1,'d'},{0,1,'d'},{0,1,'c'},{0,1,'c'},
    {0,0,'b'},{0,0,'b'},{0,0,'b'},{0,0,'b'},{0,0,'b'},{0,0,'b'},
    {0,0,'\0'},{0,0,'\0'},{0,0,'g'},{0,0,'g'},{0,0,'b'},{0,0,'b'},
    {0,1,'d'},{0,1,'d'},{0,0,'b'},{0,0,'b'},{0,1,'d'},{0,1,'d'},
    {0,1,'f'},{0,1,'f'},{0,1,'g'},{0,1,'g'},{-1,1,'a'},{-1,1,'a'},
    {-1,1,'g'},{-1,1,'g'},{-1,1,'g'},{-1,1,'g'},{-1,1,'g'},{-1,1,'g'},
    {0,1,'g'},{0,1,'g'},{0,1,'g'},{0,1,'g'},{0,1,'g'},{0,1,'g'},
    {-1,2,'e'},{-1,2,'e'},{-1,2,'e'},{-1,2,'e'},{-1,2,'e'},{-1,2,'e'},
    {0,2,'d'},{0,2,'d'},{0,2,'d'},{0,2,'d'},{0,2,'c'},{0,2,'c'},
    {-1,1,'b'},{-1,1,'b'},{-1,1,'b'},{-1,1,'b'},{-1,1,'a'},{-1,1,'a'},
    {0,1,'f'},{0,1,'f'},{0,1,'f'},{0,1,'f'},{0,1,'f'},{0,1,'f'},
    // 以下為 AI 補增（Bar 21–35）
    {0,2,'d'},{0,2,'d'},{0,2,'d'},{0,2,'d'},{0,2,'d'},{0,2,'d'},
    {0,2,'c'},{0,2,'c'},{0,2,'c'},{0,2,'c'},{-1,1,'b'},{-1,1,'b'},
    {-1,1,'b'},{-1,1,'b'},{-1,1,'b'},{-1,1,'b'},{-1,1,'b'},{-1,1,'b'},
    {0,0,'\0'},{0,0,'\0'},{-1,1,'e'},{-1,1,'e'},{0,1,'f'},{0,1,'f'},
    {0,1,'g'},{0,1,'g'},{0,1,'g',true},{0,1,'f'},{0,1,'g'},{-1,1,'a'},
    {0,1,'f'},{0,1,'f'},{0,1,'f',true},{-1,1,'e'},{0,1,'f'},{0,1,'g'},
    {-1,1,'e'},{-1,1,'e'},{0,0,'\0'},{0,0,'\0'},{0,1,'g'},{0,1,'g'},
    {0,0,'\0'},{0,0,'\0'},{-1,1,'e'},{-1,1,'e'},{0,1,'f'},{0,1,'f'},
    {0,1,'g'},{0,1,'g'},{0,1,'g',true},{0,1,'f'},{0,1,'g'},{-1,1,'a'},
    {0,1,'f'},{0,1,'f'},{0,1,'f',true},{-1,1,'e'},{0,1,'f'},{0,1,'g'},
    {-1,1,'e'},{-1,1,'e'},{0,0,'\0'},{0,0,'\0'},{0,1,'g'},{0,1,'g'},
    {0,0,'\0'},{0,0,'\0'},{0,1,'c'},{0,1,'c'},{0,1,'d'},{0,1,'d'},
    {-1,1,'e'},{-1,1,'e'},{-1,1,'e',true},{0,1,'d'},{-1,1,'e'},{0,1,'f'},
    {0,1,'d'},{0,1,'d'},{0,1,'d',true},{0,1,'c'},{0,1,'d'},{-1,1,'e'},
    {0,1,'c'},{0,1,'c'},{0,0,'\0'},{0,0,'\0'},{0,0,'\0'},{0,0,'\0'},
};

const static int rate = 9000;

static float getFreq(Note note)
{
    if(note.pitch == '\0') return 0.0f;
    float freq = 220.0f;
    int semitone = 0;
    switch (note.pitch) {
            case 'c': semitone = -9; break;
            case 'd': semitone = -7; break;
            case 'e': semitone = -5; break;
            case 'f': semitone = -4; break;
            case 'g': semitone = -2; break;
            case 'a': semitone =  0; break;
            case 'b': semitone =  2; break;
        }
    semitone += note.sharp + note.octave * 12;
    freq *= std::pow(2.0, semitone / 12.0);
    return freq;
}

static float woodwindWave(float phase_rad, float vib_rad)
{
    float p = phase_rad + 0.025f * SDL_sinf(vib_rad);
    return 0.68f * SDL_sinf(p)
         + 0.14f * SDL_sinf(2.0f * p)
         + 0.22f * SDL_sinf(3.0f * p)
         + 0.05f * SDL_sinf(4.0f * p)
         + 0.08f * SDL_sinf(5.0f * p);
}

void SDLCALL Audio1(void *userdata, SDL_AudioStream *astream, int additional_amount, int total_amount)
{
    auto *playback = static_cast<AudioPlaybackState *>(userdata);
    int &current_sine_sample = playback->current_sample;
    additional_amount /= sizeof (float);
    const int max_index = sizeof(notes1) / sizeof(Note);
    const int track_samples = max_index * 1500;

    while (additional_amount > 0) {
        float samples[1500];
        const int total = SDL_min(additional_amount, SDL_arraysize(samples));

        for (int i = 0; i < total; i++) {
            if (current_sine_sample >= track_samples) {
                samples[i] = 0.0f;
                continue;
            }

            const int index1 = current_sine_sample / 1500;
            const int note_sample = current_sine_sample % 1500;
            const bool is_new_note = index1 == 0 ||
                !(notes1[index1 - 1] == notes1[index1]) || notes1[index1].start;
            const bool continues_next = index1 + 1 < max_index &&
                notes1[index1 + 1] == notes1[index1] && !notes1[index1 + 1].start;

            const float freq = getFreq(notes1[index1]);
            const float phase = current_sine_sample * freq / (float)rate;
            float t = current_sine_sample / (float)rate;
            float wave = (freq > 0.0f) ? woodwindWave(phase * 2 * SDL_PI_F, 2.0f * SDL_PI_F * 5.2f * t) : 0.0f;

            if (is_new_note && note_sample < 300)
            {
                samples[i] = 0.48f * (note_sample / 300.0f) * wave;
            }
            else if (continues_next || note_sample < 1200)
            {
                samples[i] = 0.48f * wave;
            }
            else
            {
                samples[i] = 0.48f * ((1500 - note_sample) / 300.0f) * wave;
            }
            current_sine_sample++;
        }

        SDL_PutAudioStreamData(astream, samples, total * sizeof (float));
        additional_amount -= total;
    }
}

// ========== 以下為 AI 補增 ==========

// 左手：嚴格對照 LilyPond Wiki Bassi 第 5–39 小節（移調 -2 半音至 C 小調），每小節只彈第 1 拍
const static Note notes2[] = {
    // Bar 1–6: wdm * 3 -> d, a, d, a, d, a  ==>  C, G, C, G, C, G
    {0,0,'c'}, {0,-1,'g'}, {0,0,'c'}, {0,-1,'g'}, {0,0,'c'}, {0,-1,'g'},
    // Bar 7–14: egm aas egm a eas aas eas aas -> e, a, e, a, e, a, e, a  ==>  D, G, D, G, D, G, D, G
    {0,0,'d'}, {0,-1,'g'}, {0,0,'d'}, {0,-1,'g'}, {0,0,'d'}, {0,-1,'g'}, {0,0,'d'}, {0,-1,'g'},
    // Bar 15–18: wdm * 2 -> d, a, d, a  ==>  C, G, C, G
    {0,0,'c'}, {0,-1,'g'}, {0,0,'c'}, {0,-1,'g'},
    // Bar 19–20: g, g  ==>  F, F
    {0,-1,'f'}, {0,-1,'f'},
    // Bar 21–22: c, c  ==>  B♭, B♭
    {-1,-1,'b'}, {-1,-1,'b'},
    // Bar 23: f  ==>  E♭
    {-1,0,'e'},
    // Bar 24: b (德文記號 = B♭)  ==>  A♭
    {-1,-1,'a'},
    // Bar 25–32: {adm hgm} * 4 -> a, b, a, b, a, b, a, b  ==>  G, A♭, G, A♭, G, A♭, G, A♭
    {0,-1,'g'}, {-1,-1,'a'}, {0,-1,'g'}, {-1,-1,'a'},
    {0,-1,'g'}, {-1,-1,'a'}, {0,-1,'g'}, {-1,-1,'a'},
    // Bar 33–35: adm, aas, d -> a, a, d  ==>  G, G, C
    {0,-1,'g'}, {0,-1,'g'}, {0,0,'c'},
};

void SDLCALL Audio2(void *userdata, SDL_AudioStream *astream, int additional_amount, int total_amount)
{
    auto *playback = static_cast<AudioPlaybackState *>(userdata);
    int &current_sine_sample = playback->current_sample;
    additional_amount /= sizeof(float);
    const int total_bars = sizeof(notes2) / sizeof(Note);
    const int track_samples = total_bars * 9000;

    while (additional_amount > 0) {
        float samples[1500];
        const int total = SDL_min(additional_amount, SDL_arraysize(samples));

        for (int i = 0; i < total; i++) {
            if (current_sine_sample >= track_samples) {
                samples[i] = 0.0f;
                continue;
            }

            const int bar_index = current_sine_sample / 9000;
            const int bar_pos   = current_sine_sample % 9000;

            if (bar_pos < 3000) {
                float freq  = getFreq(notes2[bar_index]);
                float phase = current_sine_sample * freq / (float)rate;
                float env   = 1.0f;

                if (bar_pos < 300) {
                    env = bar_pos / 300.0f;
                } else if (bar_pos >= 2700) {
                    env = (3000 - bar_pos) / 300.0f;
                }

                samples[i] = 0.35f * env * SDL_sinf(phase * 2 * SDL_PI_F);
            } else {
                samples[i] = 0.0f;
            }
            current_sine_sample++;
        }

        SDL_PutAudioStreamData(astream, samples, total * sizeof(float));
        additional_amount -= total;
    }
}

bool stopAudio(SDL_AudioStream *stream)
{
    if (!SDL_PauseAudioStreamDevice(stream)) {
        return false;
    }
    return SDL_ClearAudioStream(stream);
}

bool restartAudio(SDL_AudioStream *stream, AudioPlaybackState &playback)
{
    if (!SDL_PauseAudioStreamDevice(stream) || !SDL_ClearAudioStream(stream)) {
        return false;
    }
    if (!SDL_LockAudioStream(stream)) {
        return false;
    }

    playback.current_sample = 0;
    const bool unlocked = SDL_UnlockAudioStream(stream);
    if (!unlocked) {
        return false;
    }
    return SDL_ResumeAudioStreamDevice(stream);
}