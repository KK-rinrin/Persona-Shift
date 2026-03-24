#include "MusicManager.h"
#include <DxLib.h>
#include <algorithm>

namespace {
	template<typename T>
	inline T clamp_t(const T& v, const T& lo, const T& hi)
	{
		if (v < lo) return lo;
		if (hi < v) return hi;
		return v;
	}
}

MusicManager& MusicManager::GetInstance()
{
	static MusicManager instance;
	return instance;
}

MusicManager::MusicManager()
	: masterVolume_(255), lastTickMs_(0)
{
}

MusicManager::~MusicManager()
{
	StopAll();
}

void MusicManager::Init(int masterVolume)
{
	masterVolume_ = clamp_t(masterVolume, 0, 255);
	// lastTickMs_ を初期化して次の Update で正しいデルタが取れるようにする
	lastTickMs_ = GetNowCount();
}

bool MusicManager::LoadBGM(const std::string& key, const std::string& filepath)
{
	int handle = LoadSoundMem(filepath.c_str());
	if (handle == -1) return false;
	BgmEntry e;
	e.handle = handle;
	e.curVol = 0;
	e.targetVol = 0;
	e.fadeMs = 0;
	e.playing = false;
	bgms_[key] = e;
	ChangeVolumeSoundMem(0, handle);
	return true;
}

void MusicManager::StartSynchronized(const std::vector<std::string>& keys, const std::string& firstActive)
{
	for (const auto& k : keys)
	{
		auto it = bgms_.find(k);
		if (it == bgms_.end()) continue;
		auto& e = it->second;
		if (!e.playing)
		{
			// ループ再生に変更
			PlaySoundMem(e.handle, DX_PLAYTYPE_LOOP, TRUE); // ループ再生
			e.playing = true;
		}
		e.curVol = 0;
		e.targetVol = 0;
		e.fadeMs = 0;
		ChangeVolumeSoundMem(0, e.handle);
	}
	if (!firstActive.empty())
	{
		auto it = bgms_.find(firstActive);
		if (it != bgms_.end())
		{
			it->second.targetVol = masterVolume_;
			it->second.fadeMs = 0; // Updateで差分を滑らかにする
		}
	}
}

void MusicManager::SwitchTo(const std::string& key, int fadeMs)
{
	if (fadeMs < 1) fadeMs = 1;
	for (auto& kv : bgms_)
	{
		auto& e = kv.second;
		if (!e.playing) continue;
		if (kv.first == key)
		{
			e.targetVol = masterVolume_;
			e.fadeMs = fadeMs;
		}
		else
		{
			e.targetVol = 0;
			e.fadeMs = fadeMs;
		}
	}
}

void MusicManager::Update()
{
	unsigned int now = GetNowCount();
	unsigned int delta = 0;
	if (lastTickMs_ == 0)
	{
		delta = 0;
	}
	else
	{
		delta = now - lastTickMs_;
	}
	lastTickMs_ = now;

	if (delta == 0)
	{
		// 最初のフレームや、delta 0 のときでもボリュームが target と違う場合は1刻みで近づける
		for (auto& kv : bgms_)
		{
			auto& e = kv.second;
			if (!e.playing) continue;
			if (e.curVol == e.targetVol) continue;
			int diff = e.targetVol - e.curVol;
			int step = (diff > 0) ? 1 : -1;
			e.curVol += step;
			e.curVol = clamp_t(e.curVol, 0, 255);
			ChangeVolumeSoundMem(e.curVol, e.handle);
		}
		return;
	}

	for (auto& kv : bgms_)
	{
		auto& e = kv.second;
		if (!e.playing) continue;
		if (e.curVol == e.targetVol) continue;

		if (e.fadeMs <= 0)
		{
			// 即時移行
			e.curVol = e.targetVol;
		}
		else
		{
			int diff = e.targetVol - e.curVol;
			// delta に応じた線形補間（diff * delta / fadeMs）
			int change = static_cast<int>((static_cast<long long>(diff) * static_cast<long long>(delta)) / static_cast<long long>(e.fadeMs));
			if (change == 0)
			{
				// 最低1ずつ動かす
				change = (diff > 0) ? 1 : -1;
			}
			e.curVol += change;
		}

		e.curVol = clamp_t(e.curVol, 0, 255);
		ChangeVolumeSoundMem(e.curVol, e.handle);

		// フェード完了判定（小さな誤差を吸収）
		if (e.curVol == e.targetVol)
		{
			e.fadeMs = 0;
		}
	}
}

void MusicManager::StopAll()
{
	for (auto& kv : bgms_)
	{
		auto& e = kv.second;
		if (e.handle != -1)
		{
			StopSoundMem(e.handle);
			DeleteSoundMem(e.handle);
			e.handle = -1;
			e.playing = false;
		}
	}
	bgms_.clear();
}

void MusicManager::SetMasterVolume(int v)
{
	masterVolume_ = clamp_t(v, 0, 255);
	for (auto& kv : bgms_)
	{
		auto& e = kv.second;
		if (e.targetVol > 0) e.targetVol = masterVolume_;
	}
}