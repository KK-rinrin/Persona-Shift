#pragma once

#include <string>
#include <vector>
#include <unordered_map>

class MusicManager
{
public:
	static MusicManager& GetInstance();

	// 初期化（DxLib初期化後に呼ぶ）
	void Init(int masterVolume = 255);

	// BGMを読み込む
	bool LoadBGM(const std::string& key, const std::string& filepath);

	// すべてのトラックを同期再生（音量は0に）。firstActive を指定すると最初だけ音が出る
	void StartSynchronized(const std::vector<std::string>& keys, const std::string& firstActive = "");

	// フェードで切替（ミリ秒）
	void SwitchTo(const std::string& key, int fadeMs = 500);

	// 毎フレーム呼ぶ（内部でデルタを計算）
	void Update();

	// 全停止・解放
	void StopAll();

	// マスターボリューム (0-255)
	void SetMasterVolume(int v);

private:
	MusicManager();
	~MusicManager();

	struct BgmEntry
	{
		int handle = -1;
		int curVol = 0;    // 0-255
		int targetVol = 0; // 0-255
		int fadeMs = 0;    // 残りフェード時間（ms）または目安値
		bool playing = false;
	};

	std::unordered_map<std::string, BgmEntry> bgms_;
	int masterVolume_ = 255;
	unsigned int lastTickMs_ = 0;
};