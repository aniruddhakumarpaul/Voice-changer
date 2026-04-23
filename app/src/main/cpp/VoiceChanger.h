#ifndef PHANTOMMIC_VOICECHANGER_H
#define PHANTOMMIC_VOICECHANGER_H

#include <vector>

#include "soundtouch/SoundTouch.h"

class VoiceChanger {
public:
    VoiceChanger();
    ~VoiceChanger();

    void setPitch(float pitch);
    void setFormant(float formant);
    
    // Process audio samples (Float PCM)
    void process(float* buffer, int numFrames);

private:
    soundtouch::SoundTouch* mSoundTouch;
    float mPitch = 1.0f;
};

#endif //PHANTOMMIC_VOICECHANGER_H
