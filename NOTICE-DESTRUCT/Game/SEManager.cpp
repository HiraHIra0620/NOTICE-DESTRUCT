#include "stdafx.h"
#include "SEManager.h"
#include "Player.h"

bool SEManager::Start()
{
	//.wavファイルを読み込む。
	// 効果音。
	g_soundEngine->ResistWaveFileBank(0, "Assets/sound/audiostock_6925.wav");    // zombieの息遣い。
	g_soundEngine->ResistWaveFileBank(1, "Assets/sound/audiostock_40269.wav");   // 耳鳴りBGM。
	g_soundEngine->ResistWaveFileBank(2, "Assets/sound/audiostock_857193.wav");  // zombieの歩く音。
	g_soundEngine->ResistWaveFileBank(3, "Assets/sound/audiostock_1140989.wav"); // zombieの叫び声。
	g_soundEngine->ResistWaveFileBank(4, "Assets/sound/audiostock_1408898.wav"); // 発砲音。
	g_soundEngine->ResistWaveFileBank(5, "Assets/sound/audiostock_1708523.wav"); // ジャンプスケア。
	g_soundEngine->ResistWaveFileBank(6, "Assets/sound/audiostock_52546.wav");   // 薬莢が落ちる音。
	g_soundEngine->ResistWaveFileBank(7, "Assets/sound/audiostock_206894.wav");  // 弾の装填音。
	g_soundEngine->ResistWaveFileBank(8, "Assets/sound/audiostock_161061.wav");  // シリンダー音
	g_soundEngine->ResistWaveFileBank(9, "Assets/sound/audiostock_1667690.wav");  // プレイヤーの足音
	g_soundEngine->ResistWaveFileBank(10, "Assets/sound/audiostock_857193.wav");  // zombieの足音

	return true;

}

void SEManager::Update()
{
    Player* player = FindGO<Player>("player");

    // 通常SEの管理
    for (auto it = m_oneShotSEList.begin();
        it != m_oneShotSEList.end();)
    {
        SoundSource* soundSource = it->soundSource;

        if (soundSource == nullptr)
        {
            it = m_oneShotSEList.erase(it);
            continue;
        }

        if (!soundSource->IsPlaying())
        {
            it = m_oneShotSEList.erase(it);
            DeleteGO(soundSource);
            continue;
        }

        if (player != nullptr)
        {
            float volume = CalculateVolume(
                soundSource->GetPosition(),
                player->GetPosition(),
                it->maxDistance
            );

            soundSource->SetVolume(volume);
        }

        ++it;
    }

    // ループSEの音量更新
    if (player != nullptr)
    {
        for (auto& se : m_seList)
        {
            if (se.soundSource == nullptr) continue;

            float volume = CalculateVolume(
                se.soundSource->GetPosition(),
                player->GetPosition(),
                se.maxDistance
            );

            se.soundSource->SetVolume(volume);
        }
    }
}


float SEManager::CalculateVolume(
    const Vector3& soundPosition,
    const Vector3& playerPosition,
    float maxDistance
)
{
    Vector3 distance = soundPosition - playerPosition;
    float length = distance.Length();

    if (length >= maxDistance)
    {
        return 0.0f;
    }

    return 1.0f - length / maxDistance;
}


SoundSource* SEManager::PlaySE(
    int soundNumber,
    const Vector3& soundPosition,
    float maxDistance
)
{
    SoundSource* soundSource = NewGO<SoundSource>(0);
    soundSource->Init(soundNumber);
    soundSource->SetAutoDelete(false);
    soundSource->SetPosition(soundPosition);

    Player* player = FindGO<Player>("player");
    if (player != nullptr)
    {
        float volume = CalculateVolume(
            soundPosition,
            player->GetPosition(),
            maxDistance
        );
        soundSource->SetVolume(volume);
    }

    soundSource->Play(false);

    SEData seData;
    seData.soundSource = soundSource;
    seData.maxDistance = maxDistance;
    m_oneShotSEList.push_back(seData);

    return soundSource;
}


void SEManager::StopSE(SoundSource* soundSource)
{
    if (soundSource == nullptr) return;

    for (auto it = m_oneShotSEList.begin();
        it != m_oneShotSEList.end(); ++it)
    {
        if (it->soundSource == soundSource)
        {
            soundSource->Stop();
            m_oneShotSEList.erase(it);
            DeleteGO(soundSource);
            return;
        }
    }
}


SoundSource* SEManager::PlayLoopSE(
    int soundNumber,
    const Vector3& soundPosition,
    float maxDistance
)
{
    SoundSource* soundSource = NewGO<SoundSource>(0);
    soundSource->Init(soundNumber);
    soundSource->SetPosition(soundPosition);
    soundSource->Play(true);

    SEData seData;
    seData.soundSource = soundSource;
    seData.maxDistance = maxDistance;
    m_seList.push_back(seData);

    return soundSource;
}

void SEManager::StopLoopSE(SoundSource* soundSource)
{
    if (soundSource == nullptr) return;

    for (auto it = m_seList.begin(); it != m_seList.end(); ++it)
    {
        if (it->soundSource == soundSource)
        {
            soundSource->Stop();
            m_seList.erase(it);
            DeleteGO(soundSource);
            return;
        }
    }
}


void SEManager::UpdateLoopSEPosition(
    SoundSource* soundSource,
    const Vector3& position
)
{
    if (soundSource == nullptr) return;

    soundSource->SetPosition(position);
}


void SEManager::StopAllSE()
{
    // 通常SEを停止
    for (auto& se : m_oneShotSEList)
    {
        if (se.soundSource != nullptr)
        {
            se.soundSource->Stop();
            DeleteGO(se.soundSource);
        }
    }
    m_oneShotSEList.clear();

    // ループSEを停止
    for (auto& se : m_seList)
    {
        if (se.soundSource != nullptr)
        {
            se.soundSource->Stop();
            DeleteGO(se.soundSource);
        }
    }
    m_seList.clear();
}