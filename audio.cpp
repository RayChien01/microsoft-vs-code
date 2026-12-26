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

void SDLCALL Audio1(void *userdata, SDL_AudioStream *astream, int additional_amount, int total_amount)
{
    /* total_amount is how much data the audio stream is eating right now, additional_amount is how much more it needs
       than what it currently has queued (which might be zero!). You can supply any amount of data here; it will take what
       it needs and use the extra later. If you don't give it enough, it will take everything and then feed silence to the
       hardware for the rest. Ideally, though, we always give it what it needs and no extra, so we aren't buffering more
       than necessary. */

    static int current_sine_sample = 0;
    additional_amount /= sizeof (float);  /* convert from bytes to samples */
    int max_index = sizeof(notes1) / sizeof(Note);
    while (additional_amount > 0) {
        float samples[1500];  /* this will feed 128 samples each iteration until we have enough. */
        const int total = SDL_min(additional_amount, SDL_arraysize(samples));

        int i;
        float freq;
        float phase;
        static int sec = 0;
        for (i = 0; i < total; i++) {
            int index1 = (sec * 6 + current_sine_sample / 1500) % max_index;

            freq = getFreq(notes1[index1]);
            phase = current_sine_sample * freq / (float)rate;


            if ((!(notes1[(index1 + max_index - 1) % max_index] == notes1[index1]) || notes1[index1].start) && current_sine_sample % 1500 < 300)
            {
                samples[i] = ((current_sine_sample % 1500) / 300.0f) * SDL_sinf(phase * 2 * SDL_PI_F);
            }
            else if ((notes1[(index1 + 1) % max_index] == notes1[index1] && !notes1[(index1 + 1) % max_index].start) || current_sine_sample % 1500 < 1200)
            {
                samples[i] = SDL_sinf(phase * 2 * SDL_PI_F);
            }
            else
            {
                samples[i] = ((1500 - (current_sine_sample % 1500)) / 300.0f) * SDL_sinf(phase * 2 * SDL_PI_F);
            }
            current_sine_sample++;
        }

        /* wrapping around to avoid floating-point errors */

        //sec += current_sine_sample / rate;
        //current_sine_sample %= rate;

        phase = SDL_fmod((double)current_sine_sample * freq / rate, 1.0);

        /* feed the new data to the stream. It will queue at the end, and trickle out as the hardware needs more data. */
        SDL_PutAudioStreamData(astream, samples, total * sizeof (float));
        additional_amount -= total;  /* subtract what we've just fed the stream. */
    }
}
