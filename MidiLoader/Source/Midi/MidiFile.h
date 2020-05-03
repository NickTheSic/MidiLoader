#pragma once
#include <string>
#include <vector>


namespace Midi
{
	struct TrackEvent;

	class MidiFile
	{
		uint16_t nFormat = 0;
		uint16_t nDivision = 0;
		uint16_t nTracks = 0;

		std::vector<TrackEvent> m_TrackEvents;

	public:
		MidiFile();
		MidiFile(const std::string& filename);

		~MidiFile();

		bool LoadMidi(const std::string& filename);
		bool SaveCopyMidi(const std::string& filename);

		static bool SaveMidi(const MidiFile& midi, const std::string& filename) {};

	};
};
