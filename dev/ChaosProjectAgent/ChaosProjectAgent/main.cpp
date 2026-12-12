#include "Game.h"
#include "StartupSequence.h"
#include "Sound.h"

int main()
{
    // Play suspense music during the title presentation.
    Sound::PlayMusic("Sounds/suspense.wav", false);
    Sound::SetMusicVolume(20);

    // Execute the startup sequence.
    StartupSequence::run();

    // Stop startup music.
    Sound::StopMusic();

    // Begin continuous facility ambience.
    Sound::PlayMusic("Sounds/mainmenu.wav", true);
    Sound::SetMusicVolume(20);

    // Initialize and run the game.
    Game game;
    game.run();

    // Stop both audio channels before exiting.
    Sound::Stop();
    Sound::StopMusic();

    return 0;
}