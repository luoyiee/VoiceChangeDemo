#include <jni.h>
#include "inc/fmod.hpp"
#include "fmod_errors.h"
#include <unistd.h>
#include <string>
#include <android/log.h>

#define LOGI(FORMAT, ...) __android_log_print(ANDROID_LOG_INFO,"wxx",FORMAT,##__VA_ARGS__);
#define LOGE(FORMAT, ...) __android_log_print(ANDROID_LOG_ERROR,"wxx",FORMAT,##__VA_ARGS__);

#define MODE_NORMAL 0
#define MODE_LUOLI 1
#define MODE_DASHU 2
#define MODE_JINGSONG 3
#define MODE_GAOGUAI 4
#define MODE_KONGLING 5

using namespace FMOD;

extern "C"
JNIEXPORT void JNICALL

// 注意下面需要换成自己的 app 包名
Java_com_example_voicechangedemo_utils_EffectUtils_fix(JNIEnv *env, jobject thiz, jstring path_jstr,jint type, jobject outFile) { // Added jobject outFile
    const char *input_path_cstr = env->GetStringUTFChars(path_jstr, nullptr);
    LOGI("Input audio path: %s", input_path_cstr);

    System *system = nullptr; // Initialize pointers to nullptr
    Sound *sound = nullptr;
    Channel *channel = nullptr;
    DSP *dsp = nullptr;
    float frequency = 0;
    bool playing = true;
    FMOD_RESULT result;

    bool isGeneratingFile = (outFile != nullptr); // Flag to check if we're generating a file
    const char* output_path_cstr = nullptr; // Will hold the output file path if generating

    jstring outputPathJString = nullptr; // For JNI local reference management
    jclass fileClass = nullptr;          // For JNI local reference management

    if (isGeneratingFile) {
        // Get the absolute path from the Java File object
        fileClass = env->GetObjectClass(outFile);
        if (fileClass == nullptr) {
            LOGE("Failed to get File class.");
            goto end;
        }
        jmethodID getAbsolutePathMethod = env->GetMethodID(fileClass, "getAbsolutePath", "()Ljava/lang/String;");
        if (getAbsolutePathMethod == nullptr) {
            LOGE("Failed to get getAbsolutePath method.");
            goto end;
        }
        outputPathJString = (jstring)env->CallObjectMethod(outFile, getAbsolutePathMethod);
        if (outputPathJString == nullptr) {
            LOGE("Failed to get output path string from Java.");
            goto end;
        }
        output_path_cstr = env->GetStringUTFChars(outputPathJString, nullptr);
        if (output_path_cstr == nullptr) {
            LOGE("Failed to convert output path string to C-style string.");
            goto end;
        }
        LOGI("Output file path: %s", output_path_cstr);
    } else {
        LOGI("No output file specified, will play directly.");
    }

    try {
        // 1. Create FMOD System
        result = System_Create(&system);
        if (result != FMOD_OK) { LOGE("System_Create error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }

        // --- Conditional FMOD Output Configuration ---
        if (isGeneratingFile) {
            // If outFile is provided, configure for non-real-time WAV writing
            result = system->setOutput(FMOD_OUTPUTTYPE_WAVWRITER_NRT);
            if (result != FMOD_OK) { LOGE("setOutput (WAVWRITER_NRT) error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }

            // For NRT mode, the driver is typically set to 0.
            result = system->setDriver(0);
            if (result != FMOD_OK) { LOGE("setDriver error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }

            // Initialize the system with the output file path as the extra driver data.
            result = system->init(32, FMOD_INIT_NORMAL, (void*)output_path_cstr);
            if (result != FMOD_OK) { LOGE("System::init (WAVWRITER_NRT) error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
        } else {
            // If outFile is null, configure for normal audio playback (AUDIOTRACK is default for Android)
            result = system->setOutput(FMOD_OUTPUTTYPE_AUDIOTRACK);
            if (result != FMOD_OK) { LOGE("setOutput (AUDIOTRACK) error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }

            result = system->init(32, FMOD_INIT_NORMAL, nullptr); // No extra driver data for AUDIOTRACK
            if (result != FMOD_OK) { LOGE("System::init (AUDIOTRACK) error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
        }

        // Create sound from the input audio file
        result = system->createSound(input_path_cstr, FMOD_DEFAULT, nullptr, &sound);
        if (result != FMOD_OK) { LOGE("createSound error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }

        // Apply effects based on the chosen type
        switch (type) {
            case MODE_NORMAL:
                result = system->playSound(sound, nullptr, false, &channel);
                if (result != FMOD_OK) { LOGE("playSound error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                LOGI("%s", (isGeneratingFile ? "Generating normal audio file." : "Playing normal audio."));
                break;

            case MODE_LUOLI:
                result = system->createDSPByType(FMOD_DSP_TYPE_PITCHSHIFT, &dsp);
                if (result != FMOD_OK) { LOGE("createDSPByType error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                result = dsp->setParameterFloat(FMOD_DSP_PITCHSHIFT_PITCH, 2.0f);
                if (result != FMOD_OK) { LOGE("setParameterFloat error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                result = system->playSound(sound, nullptr, false, &channel);
                if (result != FMOD_OK) { LOGE("playSound error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                result = channel->addDSP(0, dsp);
                if (result != FMOD_OK) { LOGE("addDSP error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                LOGI("%s", (isGeneratingFile ? "Generating 'Luoli' audio file." : "Playing 'Luoli' audio."));
                break;

            case MODE_DASHU:
                result = system->createDSPByType(FMOD_DSP_TYPE_PITCHSHIFT, &dsp);
                if (result != FMOD_OK) { LOGE("createDSPByType error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                result = dsp->setParameterFloat(FMOD_DSP_PITCHSHIFT_PITCH, 0.8f);
                if (result != FMOD_OK) { LOGE("setParameterFloat error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                result = system->playSound(sound, nullptr, false, &channel);
                if (result != FMOD_OK) { LOGE("playSound error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                result = channel->addDSP(0, dsp);
                if (result != FMOD_OK) { LOGE("addDSP error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                LOGI("%s", (isGeneratingFile ? "Generating 'Dashu' audio file." : "Playing 'Dashu' audio."));
                break;

            case MODE_GAOGUAI:
                result = system->playSound(sound, nullptr, false, &channel);
                if (result != FMOD_OK) { LOGE("playSound error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                result = channel->getFrequency(&frequency);
                if (result != FMOD_OK) { LOGE("getFrequency error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                frequency = frequency * 1.6f;
                result = channel->setFrequency(frequency);
                if (result != FMOD_OK) { LOGE("setFrequency error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                LOGI("%s", (isGeneratingFile ? "Generating 'Gaoguai' audio file." : "Playing 'Gaoguai' audio."));
                break;

            case MODE_KONGLING:
                result = system->createDSPByType(FMOD_DSP_TYPE_ECHO, &dsp);
                if (result != FMOD_OK) { LOGE("createDSPByType error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                result = dsp->setParameterFloat(FMOD_DSP_ECHO_DELAY, 300.0f);
                if (result != FMOD_OK) { LOGE("setParameterFloat error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                result = dsp->setParameterFloat(FMOD_DSP_ECHO_FEEDBACK, 0.5f); // Changed from 3 to 0.5 for more natural echo
                if (result != FMOD_OK) { LOGE("setParameterFloat error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                result = system->playSound(sound, nullptr, false, &channel);
                if (result != FMOD_OK) { LOGE("playSound error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                result = channel->addDSP(0, dsp);
                if (result != FMOD_OK) { LOGE("addDSP error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                LOGI("%s", (isGeneratingFile ? "Generating 'Kongling' audio file." : "Playing 'Kongling' audio."));
                break;

            case MODE_JINGSONG:
                result = system->createDSPByType(FMOD_DSP_TYPE_TREMOLO, &dsp);
                if (result != FMOD_OK) { LOGE("createDSPByType error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                result = dsp->setParameterFloat(FMOD_DSP_TREMOLO_SKEW, 0.5f);
                if (result != FMOD_OK) { LOGE("setParameterFloat error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                result = dsp->setParameterFloat(FMOD_DSP_TREMOLO_FREQUENCY, 20.0f);
                if (result != FMOD_OK) { LOGE("setParameterFloat error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                result = system->playSound(sound, 0, false, &channel);
                if (result != FMOD_OK) { LOGE("playSound error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                result = channel->addDSP(0, dsp);
                if (result != FMOD_OK) { LOGE("addDSP error: (%d) %s", result, FMOD_ErrorString(result)); goto end; }
                LOGI("%s", (isGeneratingFile ? "Generating 'Jingsong' audio file." : "Playing 'Jingsong' audio."));
                break;

            default:
                LOGE("Unknown effect type: %d", type);
                goto end;
        }
    } catch (...) {
        LOGE("%s", "An unexpected C++ exception occurred during FMOD setup or effect application.");
        goto end;
    }

    // Main processing loop
    LOGI("Starting audio processing...");
    while (playing) {
        result = system->update();
        if (result != FMOD_OK) { LOGE("system->update error: (%d) %s", result, FMOD_ErrorString(result)); break; }

        if (channel) {
            result = channel->isPlaying(&playing);
            if (result != FMOD_OK && result != FMOD_ERR_INVALID_HANDLE) {
                // FMOD_ERR_INVALID_HANDLE can happen if the channel naturally stops playing.
                // We only log critical errors, not expected termination.
                LOGE("channel->isPlaying error: (%d) %s", result, FMOD_ErrorString(result));
                break;
            }
        } else {
            // If channel is null, prevent infinite loop (e.g., if playSound failed)
            LOGE("Channel is null, stopping processing loop.");
            playing = false;
        }

        // Only usleep if we are playing in real-time.
        // For file generation (NRT), we want to process as fast as possible.
        if (!isGeneratingFile) {
            usleep(10 * 1000); // Sleep for 10 milliseconds to yield CPU for playback
        }
    }

    if (isGeneratingFile) {
        LOGI("File generation finished. Output saved to: %s", output_path_cstr);
    } else {
        LOGI("Playback finished.");
    }

    goto end;

    end:
    // Release resources in reverse order of creation.
    if (dsp) {
        result = dsp->release();
        if (result != FMOD_OK) LOGE("Error releasing DSP: (%d) %s", result, FMOD_ErrorString(result));
    }
    if (sound) {
        result = sound->release();
        if (result != FMOD_OK) LOGE("Error releasing Sound: (%d) %s", result, FMOD_ErrorString(result));
    }
    if (system) {
        result = system->close(); // This finalizes the WAV file (if NRT) AND audio hardware.
        if (result != FMOD_OK) LOGE("Error closing FMOD System: (%d) %s", result, FMOD_ErrorString(result));
        result = system->release();
        if (result != FMOD_OK) LOGE("Error releasing FMOD System: (%d) %s", result, FMOD_ErrorString(result));
    }
    env->ReleaseStringUTFChars(path_jstr, input_path_cstr);
    if (isGeneratingFile && output_path_cstr != nullptr) {
        // Release the string obtained from Java for the output path
        env->ReleaseStringUTFChars(outputPathJString, output_path_cstr);
        env->DeleteLocalRef(outputPathJString); // Clean up local reference
        env->DeleteLocalRef(fileClass); // Clean up local reference
    }
}