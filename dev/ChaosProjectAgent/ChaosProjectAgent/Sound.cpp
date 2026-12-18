// ============================================================
// Sound.cpp
// Purpose: Implements sound playback functionality using
//          the Windows Multimedia API.
// ============================================================

#include "Sound.h"
#include <Windows.h>
#include <playsoundapi.h>
#include <mmsystem.h>
#include <algorithm>
#include <vector>
#include <cstddef>

#pragma comment(lib, "winmm.lib")

// ================= Input Feedback ===========================

// Play confirmation audio for accepted input.
void Sound::PlayAccept()
{
    Play("Sounds/accept.wav");
}

// Play failure audio for rejected input.
void Sound::PlayReject()
{
    Play("Sounds/sadfail.wav");
}

// Play a sound file once.
void Sound::Play(const std::string& fileName, bool async)
{
    DWORD flags = SND_FILENAME | SND_NODEFAULT;

    if (async)
    {
        flags |= SND_ASYNC;
    }
    else
    {
        flags |= SND_SYNC;
    }

    PlaySoundA(fileName.c_str(), nullptr, flags);
}

// Play a sound file continuously.
void Sound::Loop(const std::string& fileName, bool async)
{
    DWORD flags = SND_FILENAME | SND_NODEFAULT;

    // Looping requires asynchronous playback.
    if (async)
    {
        flags |= SND_ASYNC | SND_LOOP;
    }
    else
    {
        flags |= SND_SYNC;
    }

    PlaySoundA(fileName.c_str(), nullptr, flags);
}

// Stop the currently playing sound.
void Sound::Stop()
{
    PlaySoundA(nullptr, nullptr, 0);
}

// Play background music independently of sound effects.
void Sound::PlayMusic(const std::string& fileName, bool loop)
{
    // Close any previously opened background music.
    StopMusic();

    // Open the audio file using a dedicated music alias.
    std::string command =
        "open \"" + fileName + "\" type mpegvideo alias backgroundMusic";

    // Stop if the audio file could not be opened.
    if (mciSendStringA(command.c_str(), nullptr, 0, nullptr) != 0)
    {
        return;
    }

    // Construct the playback command.
    command = "play backgroundMusic";

    // Enable continuous playback when requested.
    if (loop)
    {
        command += " repeat";
    }

    // Begin asynchronous background music playback.
    mciSendStringA(command.c_str(), nullptr, 0, nullptr);
}

// Stop and release background music.
void Sound::StopMusic()
{
    mciSendStringA("stop backgroundMusic", nullptr, 0, nullptr);
    mciSendStringA("close backgroundMusic", nullptr, 0, nullptr);
}

// Adjust background music volume.
void Sound::SetMusicVolume(int volume)
{
    // Restrict volume to the valid percentage range.
    volume = std::clamp(volume, 0, 100);

    // Convert the percentage to the MCI volume range.
    int mciVolume = volume * 10;

    // Construct the volume adjustment command.
    std::string command =
        "setaudio backgroundMusic volume to "
        + std::to_string(mciVolume);

    // Apply the requested volume.
    mciSendStringA(command.c_str(), nullptr, 0, nullptr);
}

// Play the background music assigned to the current facility day.
void Sound::PlayDailyMusic(int currentDay)
{
    // Define the daily background music volume.
    constexpr int DAILY_MUSIC_VOLUME = 20;

    // Define the rotating background music playlist.
    static const std::vector<std::string> dailyTracks =
    {
        "Sounds/innovation.wav",
        "Sounds/augmentation.wav",
        "Sounds/technology.wav",
        "Sounds/momentum.wav",
        "Sounds/inspiration.wav",
        "Sounds/opportunity.wav",
        "Sounds/routine.wav",
        "Sounds/embracethechaos.wav"
    };

    // Ensure the facility day is valid.
    if (currentDay < 1)
    {
        return;
    }

    // Determine the track assigned to the current facility day.
    const std::size_t trackIndex =
        static_cast<std::size_t>(currentDay - 1)
        % dailyTracks.size();

    // Play the selected background music.
    PlayMusic(dailyTracks[trackIndex]);

    // Apply the daily background music volume.
    SetMusicVolume(DAILY_MUSIC_VOLUME);
}