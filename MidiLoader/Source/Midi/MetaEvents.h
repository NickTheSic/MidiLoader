#pragma once
#include "MidiData.h"
#include "DataTypes.h"

namespace Midi
{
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
}