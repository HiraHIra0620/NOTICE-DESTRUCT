#pragma once

class Player;

class SEManager:public IGameObject
{
public:
    SEManager() {}
    ~SEManager(){}

    bool Start();
    void Update();


    float CalculateVolume(
        const Vector3& soundPosition,
        const Vector3& playerPosition,
        float maxDistance,
        float baseVolume
    );

    SoundSource* PlaySE(
        int soundNumber,
        const Vector3& soundPosition,
        float maxDistance = 1000.0f,
        float baseVolume = 1.0f
    );

    void StopSE(SoundSource* soundSource);

    SoundSource* PlayLoopSE(
        int soundNumber,
        const Vector3& soundPosition,
        float maxDistance = 1000.0f,
        float baseVolume = 1.0f
    );

    void UpdateLoopSEPosition(
        SoundSource* soundSource,
        const Vector3& position
    );

    void StopLoopSE(SoundSource* soundSource);

    struct SEData
    {
        SoundSource* soundSource = nullptr;
        float maxDistance = 1000.0f;
        float baseVolume = 1.0f;
    };

    // í èÌSEÇÃä«óùÉäÉXÉg
    std::vector<SEData> m_oneShotSEList;

    // Ç∑Ç◊ÇƒÇÃSEÇí‚é~
    void StopAllSE();

    std::vector<SEData> m_seList;

private:
    Player* m_player = nullptr;
    float m_playerCacheTimer = 0.0f;
};