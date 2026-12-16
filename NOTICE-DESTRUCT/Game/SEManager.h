#pragma once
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
        float maxDistance
    );

    SoundSource* PlaySE(
        int soundNumber,
        const Vector3& soundPosition,
        float maxDistance = 1000.0f
    );

    void StopSE(SoundSource* soundSource);

    SoundSource* PlayLoopSE(
        int soundNumber,
        const Vector3& soundPosition,
        float maxDistance = 1000.0f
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
    };

    // 通常SEの管理リスト
    std::vector<SEData> m_oneShotSEList;

    // すべてのSEを停止
    void StopAllSE();

    std::vector<SEData> m_seList;
};

