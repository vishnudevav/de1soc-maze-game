/*
 * audio.c
 *
 *  Created on: 05-May-2025
 *      Author: LENOVO
 */
#include "DE1SoC_WM8731/DE1SoC_WM8731.h"
#include "HPS_GPIO/HPS_GPIO.h"
#include "HPS_I2C/HPS_I2C.h"
#include "FPGA_PIO/FPGA_PIO.h"
#include <math.h>
#define SAMPLE_RATE 48000
#define DURATION_SEC 0.5
#define FREQ_HZ 440

void playwin(WM8731Ctx_t* audio)
{
    WM8731_clearFIFO(audio, true, true);
    unsigned int sampleRate;
    WM8731_getSampleRate(audio, &sampleRate);

    double freq = 440.0; // A4 note
    double phase = 0.0;
    double inc = 2.0 * M_PI * freq / sampleRate;
    double amplitude = 8388608.0;

    unsigned int totalSamples = sampleRate * 1;  // 1 second of audio
    for (unsigned int i = 0; i < totalSamples; i++) {
        unsigned int space;
       
        
        WM8731_getFIFOSpace(audio, &space);
        if (space > 0) {
            phase += inc;
            if (phase >= M_2PI) phase -= M_2PI;

            signed int sample = (signed int)(amplitude * 32767.0 * sin(phase));
            WM8731_writeSample(audio, sample, sample);
        }
    }
}
