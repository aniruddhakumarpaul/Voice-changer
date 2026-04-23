#include "VoiceChanger.h"
#include <android/log.h>

#include "soundtouch/SoundTouch.h"

#define TAG "VoiceChanger"

VoiceChanger::VoiceChanger() {
    mSoundTouch = new soundtouch::SoundTouch();
    mSoundTouch->setSampleRate(48000);
    mSoundTouch->setChannels(1);
}

VoiceChanger::~VoiceChanger() {
    delete mSoundTouch;
}

void VoiceChanger::setPitch(float pitch) {
    mPitch = pitch;
    mSoundTouch->setPitch(mPitch);
    __android_log_print(ANDROID_LOG_INFO, TAG, "Pitch shifted to: %f", pitch);
}

void VoiceChanger::process(float* buffer, int numFrames) {
    // 1. Put samples into SoundTouch
    mSoundTouch->putSamples(buffer, numFrames);

    // 2. Receive processed samples back into the same buffer
    // Note: We're doing an in-place replacement for simplicity in this turn.
    mSoundTouch->receiveSamples(buffer, numFrames);
}
