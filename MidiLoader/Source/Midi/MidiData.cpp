#include "MidiData.h"
#include "MetaEvents.h"

namespace Midi
{

	//-----------Midi Events
	MidiEvent::MidiEvent(uint8_t stat, uint8_t dat1, uint8_t dat2)
	{
		m_Status = stat;
		m_Data1 = dat1;
		m_Data2 = dat2;
	}

	MidiEvent::~MidiEvent()
	{
	}

	void MidiEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//Start Data
		outDat.push_back(m_Status);
		outDat.push_back(m_Data1);
		outDat.push_back(m_Data2);
	}

	void MidiEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	//----------Meta Events
	MetaEvent::MetaEvent()
	{
		m_EventType = TrackEvent::TrackType::MetaEvent;
	}

	MetaEvent::~MetaEvent()
	{
	}

	//------Meta Event Types
	SequenceEvent::SequenceEvent(const uint16_t& s)
	{
		m_MetaEvent = MetaEvent::Type::SequenceNumber;
		m_MetaData.resize(2);

		//TODO Check that this works
		m_MetaData.push_back((s & 0xff00) >> 7);
		m_MetaData.push_back(s & 0x00ff);
	}

	void SequenceEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void SequenceEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	TextEvent::TextEvent(const std::vector<uint8_t>& t)
	{
		m_MetaEvent = MetaEvent::Type::TextEvent;
		m_MetaData.resize(t.size());

		for (size_t i = 0; i < t.size(); i++)
		{
			m_MetaData.push_back(t[i]);
		}
	}

	void TextEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void TextEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	CopyrightEvent::CopyrightEvent(const std::vector<uint8_t>& c)
	{
		m_MetaEvent = MetaEvent::Type::Copyright;
		m_MetaData.resize(c.size());

		for (size_t i = 0; i < c.size(); i++)
		{
			m_MetaData.push_back(c[i]);
		}
	}

	void CopyrightEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void CopyrightEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	TrackNameEvent::TrackNameEvent(const std::vector<uint8_t>& t)
	{
		m_MetaEvent = MetaEvent::Type::TrackName;
		m_MetaData.resize(t.size());

		for (size_t i = 0; i < t.size(); i++)
		{
			m_MetaData.push_back(t[i]);
		}
	}

	void TrackNameEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void TrackNameEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	InstrumentEvent::InstrumentEvent(const std::vector<uint8_t>& i)
	{
		m_MetaEvent = MetaEvent::Type::Instrument;
		m_MetaData.resize(i.size());

		for (size_t j = 0; j < i.size(); j++)
		{
			m_MetaData.push_back(i[j]);
		}
	}

	void InstrumentEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void InstrumentEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	LyricEvent::LyricEvent(const std::vector<uint8_t>& l)
	{
		m_MetaEvent = MetaEvent::Type::Lyric;
		m_MetaData.resize(l.size());

		for (size_t i = 0; i < l.size(); i++)
		{
			m_MetaData.push_back(l[i]);
		}
	}

	void LyricEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void LyricEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	MarkerEvent::MarkerEvent(const std::vector<uint8_t>& m)
	{
		m_MetaEvent = MetaEvent::Type::Marker;
		m_MetaData.resize(m.size());

		for (size_t i = 0; i < m.size(); i++)
		{
			m_MetaData.push_back(m[i]);
		}
	}

	void MarkerEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void MarkerEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	CueEvent::CueEvent(const std::vector<uint8_t>& s)
	{
		m_MetaEvent = MetaEvent::Type::Cue;
		m_MetaData.resize(s.size());

		for (size_t i = 0; i < s.size(); i++)
		{
			m_MetaData.push_back(s[i]);
		}
	}

	void CueEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void CueEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	EndOfTrackEvent::EndOfTrackEvent()
	{
		m_MetaEvent = MetaEvent::Type::EndOfTrack;
	}

	void EndOfTrackEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void EndOfTrackEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	ChannelEvent::ChannelEvent(const uint8_t& c)
	{
		m_MetaEvent = MetaEvent::Type::Channel;
		m_MetaData.push_back(c);
	}

	void ChannelEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void ChannelEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	PortEvent::PortEvent(const uint8_t& p)
	{
		m_MetaEvent = MetaEvent::Type::Port;
		m_MetaData.push_back(p);
	}

	void PortEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void PortEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	TempoEvent::TempoEvent(const Tempo& t)
	{
		m_MetaEvent = MetaEvent::Type::Tempo;
		m_MetaData.resize(3);

		m_MetaData.push_back(t.t1);
		m_MetaData.push_back(t.t2);
		m_MetaData.push_back(t.t3);
	}

	TempoEvent::TempoEvent(uint8_t t1, uint8_t t2, uint8_t t3)
	{
		m_MetaEvent = MetaEvent::Type::Tempo;
		m_MetaData.resize(3);

		m_MetaData.push_back(t1);
		m_MetaData.push_back(t2);
		m_MetaData.push_back(t3);
	}

	void TempoEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void TempoEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	SMPTEEvent::SMPTEEvent(const SMPTEOffset& smpte)
	{
		m_MetaEvent = MetaEvent::Type::SMPTEOffset;
		m_MetaData.resize(5);

		m_MetaData.push_back(smpte.hours);
		m_MetaData.push_back(smpte.minutes);
		m_MetaData.push_back(smpte.seconds);
		m_MetaData.push_back(smpte.frames);
		m_MetaData.push_back(smpte.subframes);
	}

	SMPTEEvent::SMPTEEvent(uint8_t hrs, uint8_t min, uint8_t sec, uint8_t frm, uint8_t sub)
	{
		m_MetaEvent = MetaEvent::Type::SMPTEOffset;
		m_MetaData.resize(5);

		m_MetaData.push_back(hrs);
		m_MetaData.push_back(min);
		m_MetaData.push_back(sec);
		m_MetaData.push_back(frm);
		m_MetaData.push_back(sub);
	}

	SMPTEEvent::SMPTEEvent(uint8_t* dat)
	{
		m_MetaEvent = MetaEvent::Type::SMPTEOffset;
		m_MetaData.resize(5);

		for (uint8_t i = 0; i < 5; i++)
		{ //Lazy and I know the size has to be 5
			uint8_t d = dat[i];
			m_MetaData.push_back(d);
		}
	}

	void SMPTEEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void SMPTEEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	TimeSignatureEvent::TimeSignatureEvent(const TimeSignature& ts)
	{
		m_MetaEvent = MetaEvent::Type::TimeSignature;
		m_MetaData.resize(4);
		m_MetaData.push_back(ts.numerator);
		m_MetaData.push_back(ts.denominator);
		m_MetaData.push_back(ts.click);
		m_MetaData.push_back(ts.quaternote);
	}

	TimeSignatureEvent::TimeSignatureEvent(uint8_t num, uint8_t den, uint8_t clk, uint8_t qtn)
	{
		m_MetaEvent = MetaEvent::Type::TimeSignature;
		m_MetaData.resize(4);
		m_MetaData.push_back(num);
		m_MetaData.push_back(den);
		m_MetaData.push_back(clk);
		m_MetaData.push_back(qtn);
	}

	TimeSignatureEvent::TimeSignatureEvent(uint8_t* dat)
	{
		m_MetaEvent = MetaEvent::Type::TimeSignature;
		m_MetaData.resize(4);

		for (uint8_t i = 0; i < 4; i++)
		{
			uint8_t d = dat[i];
			m_MetaData.push_back(d);
		}
	}

	void TimeSignatureEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void TimeSignatureEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	ProprietaryEvent::ProprietaryEvent(const std::vector<uint8_t>& data)
	{
		m_MetaEvent = MetaEvent::Type::Proprietary;
		size_t len = data.size();
		m_MetaData.resize(len);

		for (size_t i = 0; i < len; i++)
		{
			m_MetaData.push_back(data[i]);
		}
	}

	void ProprietaryEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void ProprietaryEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	KeySignatureEvent::KeySignatureEvent(uint8_t sf, uint8_t mi)
	{
		m_MetaEvent = Type::KeySignature;
		m_MetaData.resize(2);

		m_MetaData.push_back(sf);
		m_MetaData.push_back(mi);
	}

	void KeySignatureEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_MetaData;
		for (uint8_t val : m_MetaData)
			outDat.push_back(val);
	}

	void KeySignatureEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

	//END META EVENTS

	SysexEvent::SysexEvent(std::vector<uint8_t>& data)
	{
		for (uint8_t val : data)
		{
			m_Data.push_back(val);
		}
	}

	void SysexEvent::GetData(std::vector<uint8_t>& outDat)
	{
		//outDat = m_Data;
		for (uint8_t val : m_Data)
			outDat.push_back(val);
	}

	void SysexEvent::GetSaveData(std::vector<uint8_t>& outDat)
	{
		GetData(outDat);
	}

};