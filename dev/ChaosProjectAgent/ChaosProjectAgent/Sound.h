#pragma once

// ============================================================
// Sound.h
// Purpose: Provides independent sound effect and background
//          music playback functionality.
// ============================================================

#include <string>

namespace Sound
{
    // ================= Input Feedback ===========================

    // Play confirmation audio for accepted input.
    void PlayAccept();

    // Play failure audio for rejected input.
    void PlayReject();
    
    // ==================== Sound Effects =====================

    // Play a sound file once.
    void Play(const std::string& fileName, bool async = true);

    // Loop a sound file.
    void Loop(const std::string& fileName, bool async = true);

    // Stop sound effect playback.
    void Stop();

    // ================== Background Music ====================

    // Play background music independently of sound effects.
    void PlayMusic(const std::string& fileName, bool loop = true);

    // Stop background music.
    void StopMusic();

    // Adjust background music volume (0-100).
    void SetMusicVolume(int volume);

    // Play the background music assigned to the current facility day.
    void PlayDailyMusic(int currentDay);
}