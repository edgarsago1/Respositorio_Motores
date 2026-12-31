#include "../../include/Engine/AudioManager.hpp"

#include <algorithm>
#include <iostream>

bool AudioManager::Init(int maxSoundTracks){
    // El mixer ya fue creador o el número máximo de pistas de audio es 0
    if (m_mixer || maxSoundTracks <= 0)
        return false;

    if (!MIX_Init()){
        std::cerr << "Error al inicializar SDL_mixer: "  << SDL_GetError() << '\n';
        return false;
    }
    //Crear el mezclador desde SDL y pasarlo como apuntador
    m_mixer.reset(MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr));
    // Verificar que se haya creador el mixer correctamente 
    if (!m_mixer){
        std::cerr << "Error al crear mixer: " << SDL_GetError() << '\n';
        MIX_Quit();
        return false;
    }

    // Crear el apuntador de música en reproducción 
    m_musicTrack.reset(MIX_CreateTrack(m_mixer.get()));
    //Verificar que se haya creado el recurso correctamente
    if (!m_musicTrack){
        std::cerr << "Error al crear music track: " << SDL_GetError() << '\n';
        Shutdown();
        return false;
    }
    // Creamos la lista con efectos de sonido que se pueden reproducir de manera simultánea.
    m_soundTracks.reserve(maxSoundTracks);
    for (int i = 0; i < maxSoundTracks; ++i){
        TrackPtr track(MIX_CreateTrack(m_mixer.get())
        );
        if (!track){
            std::cerr << "Error al crear sound track: " << SDL_GetError() << '\n';
            Shutdown();
            return false;
        }
        m_soundTracks.push_back(std::move(track));
    }
    return true;
}

bool AudioManager::LoadSound(const std::string& id, const std::string& path){
    if (!m_mixer)
        return false;
    if (m_sounds.contains(id))
        return true;
    AudioPtr sound(MIX_LoadAudio(m_mixer.get(), path.c_str(), true)); //True: Decodificar antes de terminar la carga. False: Decodificar conforme lo requiera la mezcla
    if (!sound){
        std::cerr << "Error al cargar sonido: " << path << " | "  << SDL_GetError() << '\n';
        return false;
    }
    // Agregamos el sonido al diccionario de sonidos pre-cargados
    m_sounds.emplace(id, std::move(sound));
    return true;
}

bool AudioManager::LoadMusic(const std::string& id,const std::string& path){
    if (!m_mixer)
        return false;
    if (m_music.contains(id))
        return true;
    AudioPtr music(MIX_LoadAudio(m_mixer.get(), path.c_str(), false)); //True: Decodificar antes de terminar la carga. False: Decodificar conforme lo requiera la mezcla
    if (!music){
        std::cerr << "Error al cargar música: " << path << " | " << SDL_GetError() << '\n';
        return false;
    }
    // Agregamos el track de música al diccionario de música cargada para el juego
    m_music.emplace(id, std::move(music));
    return true;
}

MIX_Audio* AudioManager::GetSound(const std::string& id) const{
    auto it = m_sounds.find(id);
    //En caso de no encontrar el id dentro del diccionario
    if (it == m_sounds.end())
        return nullptr;
    return it->second.get();
}

MIX_Audio* AudioManager::GetMusic(const std::string& id) const{
    auto it = m_music.find(id);
    //En caso de no encontrar el id dentro del diccionario
    if (it == m_music.end())
        return nullptr;
    return it->second.get();
}

MIX_Track* AudioManager::GetFreeSoundTrack(){
    for (auto& track : m_soundTracks){
        if (!MIX_TrackPlaying(track.get()) && !MIX_TrackPaused(track.get())){
            return track.get();
        }
    }
    return nullptr;
}

MIX_Track* AudioManager::PlaySound(const std::string& id, float volume){
    MIX_Audio* sound = GetSound(id);
    if (!sound){
        std::cerr << "Sonido no encontrado: "   << id << '\n';
        return nullptr;
    }
    // Buscamos alguna pista de reproducción libre sin usar
    MIX_Track* track = GetFreeSoundTrack();
    //En caso de que el máximo número de pistas a reproducir al mismo tiempo se agote
    if (!track){
        std::cerr << "No hay pistas libres\n";
        return nullptr;
    }
    // Asignar la pista libre al sonido a reproducir
    if (!MIX_SetTrackAudio(track, sound)){
        std::cerr << SDL_GetError() << '\n';
        return nullptr;
    }
    // Configurar la ganancia (Volumen en este caso) a la pista de audio
    MIX_SetTrackGain(track, std::max(0.0f, volume));
    // Reproducir el sonido 
    if (!MIX_PlayTrack(track, 0)){
        std::cerr << SDL_GetError() << '\n';
        return nullptr;
    }

    return track;
}

bool AudioManager::PlayMusic(const std::string& id, int loops, float volume){
    //Buscar la pista de música mediante id
    MIX_Audio* music = GetMusic(id);
    if (!music || !m_musicTrack){
        std::cerr << "Música no encontrada: " << id << '\n';
        return false;
    }
    // Detener la reproducción de cualquier pista de música que se reproduce previamente
    MIX_StopTrack(m_musicTrack.get(), 0);
    if (!MIX_SetTrackAudio(m_musicTrack.get(), music)){
        std::cerr << SDL_GetError() << '\n';
        return false;
    }
    // Configurar la ganancia (Volumen en este caso) a la pista de música
    MIX_SetTrackGain(m_musicTrack.get(),std::max(0.0f, volume));
    SDL_PropertiesID options = SDL_CreateProperties();
    if (!options)
        return false;
    // Crear una propiedad de repetición: La música se repite "loops" veces
    SDL_SetNumberProperty(options,MIX_PROP_PLAY_LOOPS_NUMBER, loops);
    bool result = MIX_PlayTrack(m_musicTrack.get(), options);
    SDL_DestroyProperties(options);
    if (!result) {
        std::cerr << SDL_GetError() << '\n';
        return false;
    }
    return true;
}

bool AudioManager::StopSound(MIX_Track* track){
    if (!track)
        return false;
    if (!MIX_StopTrack(track, 0)){ // Intenta detener el track dentro de las pistas activas
        std::cerr << "Error al detener track: "  << SDL_GetError() << '\n';
        return false;
    }
    return true;
}

void AudioManager::StopMusic(){
    if (m_musicTrack)
        MIX_StopTrack(m_musicTrack.get(), 0);
}

void AudioManager::PauseMusic(){
    if (m_musicTrack)
        MIX_PauseTrack(m_musicTrack.get());
}

void AudioManager::ResumeMusic(){
    if (m_musicTrack)
        MIX_ResumeTrack(m_musicTrack.get());
}

void AudioManager::SetMusicVolume(float volume){
    if (m_musicTrack){
        MIX_SetTrackGain(m_musicTrack.get(), std::max(0.0f, volume));
    }
}

void AudioManager::StopAllSounds(){
    for (auto& track : m_soundTracks){
        MIX_StopTrack(track.get(), 0);
    }
}

AudioManager::~AudioManager(){
    Shutdown();
}

void AudioManager::Shutdown(){
    if (!m_mixer)
        return;
    StopAllSounds();
    StopMusic();
    // Liberar pistas
    m_soundTracks.clear();
    m_musicTrack.reset();
    // Liberar recursos
    m_sounds.clear();
    m_music.clear();
    // Liberar mezclador
    m_mixer.reset();
    // Finalizar SDL_mixer
    MIX_Quit();
}