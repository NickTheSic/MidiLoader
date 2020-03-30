#pragma once
#include <string>
#include <vector>


struct TrackEvent
{
	uint32_t m_DeltaTime;

	enum class EventType
	{
		MidiEvent,
		MetaEvent,
		SysexEvent,

		NotSet,
	} m_EventType;
};


struct MidiEvent : TrackEvent
{
	MidiEvent();
	~MidiEvent();
};

struct MetaEvent : TrackEvent
{
	MetaEvent();
	MetaEvent(const MetaEvent& metaEvent);
	~MetaEvent();

	//Bytes to read = FF Type Len dat
	enum class Type : uint8_t
	{

		SequenceNumber = 0x00,

		TextEvent = 0x01,
		Copyright = 0x02,
		TrackName = 0x03,
		Instrument = 0x04,
		Lyric = 0x05,
		Marker = 0x06,
		Cue = 0x07,

		Channel = 0x20,
		Port = 0x21,

		EndOfTrack = 0x2F,

		Tempo = 0x51,
		SMPTEOffset = 0x54,
		TimeSignature = 0x58,
		KeySignature = 0x59,

		Proprietary = 0x7f,

		NotSet = 0x80, 

	} m_Event;

	union EventData
	{
		EventData();
		EventData(const std::string& text);
		~EventData();

		uint16_t m_SequenceNum;

		std::string m_Text;
		std::string m_Copyright;
		std::string m_TrackName;
		std::string m_Instrument;
		std::string m_Lyric;
		std::string m_Marker;
		std::string m_Cue;

		uint8_t m_Channel;
		uint8_t m_Port;

		struct TempoT
		{
			uint8_t t1;
			uint8_t t2;
			uint8_t t3;

			uint32_t Value();

			TempoT operator= (const uint32_t& val);

		} m_Tempo3Byte;

		uint32_t m_TempoUint;

		struct SMPTEOffset
		{
			uint8_t hours;
			uint8_t minutes;
			uint8_t seconds;
			uint8_t frames;
			uint8_t subframes;
		} m_SMPTEOffset;

		struct TimeSignature
		{
			uint8_t numerator;
			uint8_t denominator;
			uint8_t click;
			uint8_t quaternote;
		} m_TimeSignature;

	} m_EventData;

};

struct SysexEvent : TrackEvent
{

};

class MidiTrack
{
public:
	MidiTrack();
	~MidiTrack();

	uint32_t GetTrackLength();
	void SetTrackLength(uint32_t len);

private:
	uint32_t m_TrackLength;

protected:
	std::vector<TrackEvent> m_Events;

};