#pragma once

#include <SDL3/SDL.h>
#include <SDL3_mixer/SDL_mixer.h>

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

// Seguimos el principio de ResourceManager para destruir recursos: Verificamos que primero existan dichos recursos para después proceder a eliminarlos
struct AudioDeleter{
    void operator()(MIX_Audio* audio) const
    {
        if (audio)
            MIX_DestroyAudio(audio);
    }
};

struct TrackDeleter{
    void operator()(MIX_Track* track) const
    {
        if (track)
            MIX_DestroyTrack(track);
    }
};

struct MixerDeleter{
    void operator()(MIX_Mixer* mixer) const
    {
        if (mixer)
            MIX_DestroyMixer(mixer);
    }
};

class AudioManager
{
public:

    using AudioPtr = std::unique_ptr<MIX_Audio, AudioDeleter>;

    using TrackPtr = std::unique_ptr<MIX_Track, TrackDeleter>;

    using MixerPtr = std::unique_ptr<MIX_Mixer, MixerDeleter>;

private:

    // Mezclador principal que produce la salida de audio
    MixerPtr m_mixer;

    // Diccionario con los sonidos pre-cargados
    std::unordered_map<std::string, AudioPtr> m_sounds;

    // Diccionario con la música pre-cargada
    std::unordered_map<std::string, AudioPtr> m_music;

    // Una lista que guarda la cantidad de sonidos reproducidos al mismo tiempo 
    std::vector<TrackPtr> m_soundTracks;

    // Un puntero a la música que está siendo reproducida en un preciso momento 
    TrackPtr m_musicTrack;

public:

    AudioManager() = default;

    ~AudioManager();

    AudioManager(const AudioManager&) = delete;

    AudioManager& operator=(const AudioManager&) = delete;

    //Incializa el mezclador de audio y crea las pistas de reproducción de sonido
    bool Init(int maxSoundTracks = 16);

    // Carga un efecto de sonido desde un archivo y lo almacena en el diccionario de sonidos
    bool LoadSound(const std::string& id, const std::string& path);

    // Carga música desde un archivo y lo almacena en el diccionario de música
    bool LoadMusic(const std::string& id, const std::string& path);

    // Devolver la pista de audio asociada a un id
    MIX_Audio* GetSound(const std::string& id) const;

    // Devolver la pista de música asociada a un id
    MIX_Audio* GetMusic(const std::string& id) const;

    //Reproducir un sonido mediante el mezclador, pasamos id del sonido y un volumen (0.0 A 1.0)
    MIX_Track* PlaySound(const std::string& id, float volume = 1.0f);

    //Reproducir músicamediante el mezclador, pasamos id de la música y un volumen (0.0 A 1.0)
    bool PlayMusic(const std::string& id, int loops = -1, float volume = 1.0f);

    // Funciones de control (Nombres auto-explicativos)
    bool StopSound(MIX_Track* track);

    void StopMusic();

    void PauseMusic();

    void ResumeMusic();

    void SetMusicVolume(float volume);

    void StopAllSounds();

    //Liberar los recursos usados por nuestro manager de sonido
    void Shutdown();

private:

    MIX_Track* GetFreeSoundTrack();
};