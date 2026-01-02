#pragma once

class InteractableEntity : public Entity {
public:
    InteractableEntity(SDL_Texture* sprite, int gridX, int gridY) : Entity(sprite, gridX, gridY) {}
    void setSpawnPointID(const std::string& spawnID) {
        m_spawnID = spawnID;
    }
    void setTeleportTarget(std::string teleportTarget) {
        m_teleportTarget = teleportTarget;
    }
    std::string getSpawnPointID() const {
        return m_spawnID;
    }
    std::string getTeleportTarget() const {
        return m_teleportTarget;
    }
private:
    std::string m_spawnID = "";
    std::string m_teleportTarget = "";
};
