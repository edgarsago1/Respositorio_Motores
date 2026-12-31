#include "../../../include/Engine/Components/AudioComponent.hpp"

#include <iostream>

void AudioComponent::AddSound(const std::string& action, const std::string& soundID){
    m_sounds.insert_or_assign(action, soundID);
}

MIX_Track* AudioComponent::PlaySound(const std::string& action, float volume){
    if (!m_audioManager)
        return nullptr;
    auto it = m_sounds.find(action);
    if (it == m_sounds.end()){
        std::cerr << "Acción de audio no encontrada: "  << action << '\n';
        return nullptr;
    }

    return m_audioManager->PlaySound(it->second, volume);
}