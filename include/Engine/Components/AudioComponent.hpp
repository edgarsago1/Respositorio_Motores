#pragma once

#include "../Component.hpp"
#include "../AudioManager.hpp"

#include <string>
#include <unordered_map>

class AudioComponent : public Component
{
private:

    AudioManager* m_audioManager{nullptr};

    std::unordered_map<std::string, std::string> m_sounds;

    std::unordered_map<std::string, MIX_Track*> m_activeTracks;
public:
    
    // Constructor: A cada componente solo le damos un apuntador al administrador de recursos 
    AudioComponent(AudioManager* audioManager) : m_audioManager(audioManager){}   

    // Añadir un sonido a la entidad: En este caso tenemos un ID para la acción que la entidad hace y un id que dirige hasta el archivo 
    void AddSound(const std::string& action, const std::string& soundID);

    // Simplemente 
    MIX_Track* PlaySound(const std::string& action, float volume = 1.0f);

    void StopSound(const std::string& action);
};