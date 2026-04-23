#ifndef PHANTOMMIC_AUDIOENGINE_H
#define PHANTOMMIC_AUDIOENGINE_H

#include <jni.h>
#include <string>
#include <oboe/Oboe.h>
#include "VoiceChanger.h"

class AudioEngine : public oboe::AudioStreamCallback {
public:
    static AudioEngine* getInstance();
    void start();
    void stop();
    void setPitch(float pitch);

    // Oboe Callback
    oboe::DataCallbackResult onAudioReady(
        oboe::AudioStream *audioStream,
        void *audioData,
        int32_t numFrames) override;

private:
    AudioEngine();
    static AudioEngine* instance;
    std::shared_ptr<oboe::AudioStream> mStream;
    VoiceChanger mVoiceChanger;
};

#endif //PHANTOMMIC_AUDIOENGINE_H
