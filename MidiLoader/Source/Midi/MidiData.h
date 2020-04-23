#pragma once
#include <string>
#include <vector>

namespace Midi
{

	struct TrackEvent
	{
		uint32_t m_DeltaTime;

		enum class TrackType : uint8_t
		{
			MidiEvent,
			MetaEvent,
			SysexEvent,

			NotSet,
		} m_EventType;
	};

	struct MidiEvent : TrackEvent
	{
		MidiEvent(uint8_t stat, uint8_t dat1, uint8_t dat2);
		~MidiEvent();

		uint8_t m_Status, m_Data1, m_Data2;
	};

	//START META EVENTS
	struct MetaEvent : TrackEvent
	{
		MetaEvent();
		~MetaEvent();

		//Bytes to read = FF Type Len dat
		enum class Type : uint8_t
		{
			//Short
			SequenceNumber = 0x00,

			//Text
			TextEvent = 0x01,
			Copyright = 0x02,
			TrackName = 0x03,
			Instrument = 0x04,
			Lyric = 0x05,
			Marker = 0x06,
			Cue = 0x07,

			//Char
			Channel = 0x20,
			Port = 0x21,

			EndOfTrack = 0x2F,

			//Custom Types
			Tempo = 0x51,
			SMPTEOffset = 0x54,
			TimeSignature = 0x58,
			KeySignature = 0x59,

			Proprietary = 0x7f,

			NotSet = 0x80,

		} m_MetaEvent;

		std::vector<uint8_t> m_MetaData;

	};

	struct SysexEvent : TrackEvent
	{
		SysexEvent();
	};
};