#include "AudioEngine.h"
#include <android/log.h>

#define TAG "PhantomMicEngine"

AudioEngine* AudioEngine::instance = nullptr;

AudioEngine::AudioEngine() {
    __android_log_print(ANDROID_LOG_INFO, TAG, "AudioEngine initialized");
}

AudioEngine* AudioEngine::getInstance() {
    if (instance == nullptr) {
        instance = new AudioEngine();
    }
    return instance;
}

void AudioEngine::start() {
    __android_log_print(ANDROID_LOG_INFO, TAG, "Audio Engine Starting...");

    oboe::AudioStreamBuilder builder;
    builder.setFormat(oboe::AudioFormat::Float)
           ->setChannelCount(oboe::ChannelCount::Mono)
           ->setPerformanceMode(oboe::PerformanceMode::LowLatency)
           ->setSharingMode(oboe::SharingMode::Exclusive)
           ->setCallback(this)
           ->setDirection(oboe::Direction::Input);

    oboe::Result result = builder.openStream(mStream);
    if (result != oboe::Result::OK) {
        __android_log_print(ANDROID_LOG_ERROR, TAG, "Failed to open stream. Error: %s", oboe::convertToText(result));
        return;
    }

    mStream->requestStart();
    __android_log_print(ANDROID_LOG_INFO, TAG, "Audio Engine Started Successfully");
}

void AudioEngine::stop() {
    if (mStream) {
        mStream->stop();
        mStream->close();
        mStream.reset();
    }
    __android_log_print(ANDROID_LOG_INFO, TAG, "Audio Engine Stopped");
}

oboe::DataCallbackResult AudioEngine::onAudioReady(
    oboe::AudioStream *audioStream,
    void *audioData,
    int32_t numFrames) {

    // Process the audio samples through our VoiceChanger
    mVoiceChanger.process(static_cast<float*>(audioData), numFrames);
    
    return oboe::DataCallbackResult::Continue;
}

void AudioEngine::setPitch(float pitch) {
    __android_log_print(ANDROID_LOG_INFO, TAG, "Pitch set to %f", pitch);
    mVoiceChanger.setPitch(pitch);
}

extern "C" JNIEXPORT void JNICALL
Java_com_phantom_mic_MainActivity_startEngine(JNIEnv* env, jobject /* this */) {
    AudioEngine::getInstance()->start();
}

extern "C" JNIEXPORT void JNICALL
Java_com_phantom_mic_MainActivity_stopEngine(JNIEnv* env, jobject /* this */) {
    AudioEngine::getInstance()->stop();
}

extern "C" JNIEXPORT void JNICALL
Java_com_phantom_mic_MainActivity_setPitch(JNIEnv* env, jobject /* this */, jfloat pitch) {
    AudioEngine::getInstance()->setPitch(pitch);
}
