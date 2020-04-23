#pragma once
#include <string>
#include <vector>

//namespace Midi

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
	MidiEvent(uint8_t stat, uint8_t dat1, uint8_t dat2);
	~MidiEvent();

	uint8_t m_Status, m_Data1, m_Data2;
};

//START META EVENTS
struct MetaEvent : TrackEvent
{
	MetaEvent();
	~MetaEvent();

	//uint32_t m_Length;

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

struct SequenceEvent : MetaEvent
{
	SequenceEvent(const uint16_t& s);
};

struct TextEvent : MetaEvent
{
	TextEvent(const std::vector<uint8_t>& t);
};

struct CopyrightEvent : MetaEvent
{
	CopyrightEvent(const std::vector<uint8_t>& c);
};

struct TrackNameEvent : MetaEvent
{
	TrackNameEvent(const std::vector<uint8_t>& t);
};

struct InstrumentEvent : MetaEvent
{
	InstrumentEvent(const std::vector<uint8_t>& i);
};

struct LyricEvent : MetaEvent
{
	LyricEvent(const std::vector<uint8_t>& l);
};

struct MarkerEvent : MetaEvent
{
	MarkerEvent(const std::vector<uint8_t>& m);
};

struct CueEvent : MetaEvent
{
	CueEvent(const std::vector<uint8_t>& s);
};

struct EndOfTrackEvent : MetaEvent
{
	EndOfTrackEvent();
};

struct ChannelEvent : MetaEvent
{
	ChannelEvent(const uint8_t& c);
};

struct PortEvent : MetaEvent
{
	PortEvent(const uint8_t& p);
};

struct TempoEvent : MetaEvent
{
	TempoEvent(const Tempo& t);
	TempoEvent(uint8_t t1, uint8_t t2, uint8_t t3);
};

struct SMPTEEvent : MetaEvent
{
	SMPTEEvent(const SMPTEOffset& smpte);
	SMPTEEvent(uint8_t hrs, uint8_t min, uint8_t sec, uint8_t frm, uint8_t sub);
	SMPTEEvent(uint8_t* dat);
};

struct TimeSignatureEvent : MetaEvent
{
	TimeSignatureEvent(const TimeSignature& ts);
	TimeSignatureEvent(uint8_t num, uint8_t den, uint8_t clk, uint8_t qtn);
	TimeSignatureEvent(uint8_t* dat);
};

struct KeySignatureEvent : MetaEvent
{
	//sf = Key - -7 to -1 is flat 0 is C 1 to 7 is sharp
	//mi = scale - (0)major or (1)minor
	KeySignatureEvent(uint8_t sf, uint8_t mi);
};

struct ProprietaryEvent : MetaEvent
{
	ProprietaryEvent(const std::vector<uint8_t>& data);
};
//END META EVENTS


struct SysexEvent : TrackEvent
{
	SysexEvent();
};
