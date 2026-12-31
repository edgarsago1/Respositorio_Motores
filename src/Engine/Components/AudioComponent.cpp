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
    // Buscar reproducción anterior de esa acción
    auto trackIt = m_activeTracks.find(action);
    // Si encuentra que la acción fue realizada con anterioridad por la misma entidad, fuerza a detener el sonido de la acción igual siendo reproducida (si hay)
    // Y la elimina de la lista
    if (trackIt != m_activeTracks.end()){
        m_audioManager->StopSound(trackIt->second);
        m_activeTracks.erase(trackIt);
    }
    // Solicitar nueva reproducción
    MIX_Track* track = m_audioManager->PlaySound(it->second, volume
        );
    // Registrar pista únicamente si tuvo éxito en las pistas activas
    if (track != nullptr)
        m_activeTracks[action] = track;
    return track;
}

void AudioComponent::StopSound(const std::string& action){
    if (!m_audioManager)
        return;
    auto it = m_activeTracks.find(action);
    if (it == m_activeTracks.end()) // Si no se encuentra en las pistas activas no hace nada
        return;

    //ordena detener el sonido en el manager
    m_audioManager->StopSound(it->second);
    // Elimina de la lista de pistas activas
    m_activeTracks.erase(it);
}