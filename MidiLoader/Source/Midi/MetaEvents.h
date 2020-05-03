#pragma once
#include "MidiData.h"
#include "DataTypes.h"

namespace Midi
{
	struct SequenceEvent : MetaEvent
	{
		SequenceEvent(const uint16_t& s);
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};

	struct TextEvent : MetaEvent
	{
		TextEvent(const std::vector<uint8_t>& t);
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};

	struct CopyrightEvent : MetaEvent
	{
		CopyrightEvent(const std::vector<uint8_t>& c);
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};

	struct TrackNameEvent : MetaEvent
	{
		TrackNameEvent(const std::vector<uint8_t>& t);
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};

	struct InstrumentEvent : MetaEvent
	{
		InstrumentEvent(const std::vector<uint8_t>& i);
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};

	struct LyricEvent : MetaEvent
	{
		LyricEvent(const std::vector<uint8_t>& l);
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};

	struct MarkerEvent : MetaEvent
	{
		MarkerEvent(const std::vector<uint8_t>& m);
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};

	struct CueEvent : MetaEvent
	{
		CueEvent(const std::vector<uint8_t>& s);
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};

	struct EndOfTrackEvent : MetaEvent
	{
		EndOfTrackEvent();
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};

	struct ChannelEvent : MetaEvent
	{
		ChannelEvent(const uint8_t& c);
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};

	struct PortEvent : MetaEvent
	{
		PortEvent(const uint8_t& p);
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};

	struct TempoEvent : MetaEvent
	{
		TempoEvent(const Tempo& t);
		TempoEvent(uint8_t t1, uint8_t t2, uint8_t t3);
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};

	struct SMPTEEvent : MetaEvent
	{
		SMPTEEvent(const SMPTEOffset& smpte);
		SMPTEEvent(uint8_t hrs, uint8_t min, uint8_t sec, uint8_t frm, uint8_t sub);
		SMPTEEvent(uint8_t* dat);
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};

	struct TimeSignatureEvent : MetaEvent
	{
		TimeSignatureEvent(const TimeSignature& ts);
		TimeSignatureEvent(uint8_t num, uint8_t den, uint8_t clk, uint8_t qtn);
		TimeSignatureEvent(uint8_t* dat);
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};

	struct KeySignatureEvent : MetaEvent
	{
		//sf = Key - -7 to -1 is flat 0 is C 1 to 7 is sharp
		//mi = scale - (0)major or (1)minor
		KeySignatureEvent(uint8_t sf, uint8_t mi);
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};

	struct ProprietaryEvent : MetaEvent
	{
		ProprietaryEvent(const std::vector<uint8_t>& data);
		void GetData(std::vector<uint8_t>& outDat) override;
		void GetSaveData(std::vector<uint8_t>& outDat) override;
	};
}