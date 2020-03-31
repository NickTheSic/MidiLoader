#pragma once
#include <string>
#include <vector>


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


struct Tempo
{
	uint8_t t1;
	uint8_t t2;
	uint8_t t3;

	inline uint32_t Value();

	Tempo operator= (const uint32_t& val);
	Tempo operator= (const Tempo& t);
};

struct SMPTEOffset
{
	uint8_t hours;
	uint8_t minutes;
	uint8_t seconds;
	uint8_t frames;
	uint8_t subframes;

	SMPTEOffset operator= (const SMPTEOffset& sm);
};


struct TimeSignature
{
	uint8_t numerator;
	uint8_t denominator;
	uint8_t click;
	uint8_t quaternote;

	TimeSignature operator= (const TimeSignature& t);
};


struct MidiEvent : TrackEvent
{
	MidiEvent();
	~MidiEvent();
};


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

};

struct SequenceEvent : MetaEvent
{
	SequenceEvent();
	SequenceEvent(const uint16_t& s);
	uint16_t m_SequenceNum;
};

struct TextEvent : MetaEvent
{
	TextEvent();
	TextEvent(const std::string& t);
	std::string m_Text;
};

struct CopyrightEvent : MetaEvent
{
	CopyrightEvent();
	CopyrightEvent(const std::string& c);
	std::string m_Copyright;
};

struct TrackNameEvent : MetaEvent
{
	TrackNameEvent();
	TrackNameEvent(const std::string& t);
	std::string m_TrackName;
};

struct InstrumentEvent : MetaEvent
{
	InstrumentEvent();
	InstrumentEvent(const std::string& i);
	std::string m_InstrumentName;
};

struct LyricEvent : MetaEvent
{
	LyricEvent();
	LyricEvent(const std::string& l);
	std::string m_Lyric;
};

struct MarkerEvent : MetaEvent
{
	MarkerEvent();
	MarkerEvent(const std::string& m);
	std::string m_Marker;
};

struct CueEvent : MetaEvent
{
	CueEvent();
	CueEvent(const std::string& s);
	std::string m_Cue;
};

struct EndOfTrackEvent : MetaEvent
{
	EndOfTrackEvent();
};

struct ChannelEvent : MetaEvent
{
	ChannelEvent();
	ChannelEvent(const uint8_t& c);
	uint8_t m_Channel;
};

struct PortEvent : MetaEvent
{
	PortEvent();
	PortEvent(const uint8_t& p);
	uint8_t m_Port;
};

struct TempoEvent : MetaEvent
{
	TempoEvent();
	TempoEvent(const Tempo& t);
	Tempo m_Tempo;
};

struct SMPTEEvent : MetaEvent
{
	SMPTEEvent();
	SMPTEEvent(const SMPTEOffset& smpte);
	SMPTEOffset m_SMPTE;
};

struct TimeSignatureEvent : MetaEvent
{
	TimeSignatureEvent();
	TimeSignatureEvent(const TimeSignature& ts);
	TimeSignature m_TimeSignature;
};

struct ProprietaryEvent : MetaEvent
{
	ProprietaryEvent();
};

struct SysexEvent : TrackEvent
{
	SysexEvent();
};

struct MidiTrack
{
	uint32_t m_TrackLength;

	std::vector<TrackEvent> m_Events;
};