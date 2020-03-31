#include "MidiData.h"

//-----------Midi Events
MidiEvent::MidiEvent()
{
}

MidiEvent::~MidiEvent()
{
}


//----------Meta Events
MetaEvent::MetaEvent()
{
	m_EventType = TrackEvent::TrackType::MetaEvent;
	m_MetaEvent = Type::NotSet;
}

MetaEvent::~MetaEvent()
{
}


//--------Tempo 
uint32_t Tempo::Value()
{
	uint32_t t = 0;
	t |= t1 << 16;
	t |= t2 << 8;
	t |= t3;
	return t;
}

Tempo Tempo::operator=(const uint32_t& val)
{
	t1 = (val >> 16) & 0xff;
	t2 = (val >> 8) & 0xff;
	t3 = val & 0xff;
	return *this;
}

Tempo Tempo::operator=(const Tempo& t)
{
	t1 = t.t1;
	t2 = t.t2;
	t3 = t.t3;

	return *this;
}


//------- Operator=
SMPTEOffset SMPTEOffset::operator=(const SMPTEOffset& sm)
{
	hours = sm.hours;
	minutes = sm.minutes;
	seconds = sm.seconds;
	frames = sm.frames;
	subframes = sm.subframes;

	return *this;
}

TimeSignature TimeSignature::operator=(const TimeSignature& t)
{
	numerator = t.numerator;
	denominator = t.denominator;
	click = t.click;
	quaternote = t.quaternote;
	return *this;
}


//------Meta Event Types
SequenceEvent::SequenceEvent()
{
	m_MetaEvent = MetaEvent::Type::SequenceNumber;
	m_SequenceNum = 0;
}

SequenceEvent::SequenceEvent(const uint16_t& s)
{
	m_MetaEvent = MetaEvent::Type::SequenceNumber;
	m_SequenceNum = s;
}

TextEvent::TextEvent()
{
	m_MetaEvent = MetaEvent::Type::TextEvent;
	m_Text = "";
}

TextEvent::TextEvent(const std::string& t)
{
	m_MetaEvent = MetaEvent::Type::TextEvent;
	m_Text = t;
}

CopyrightEvent::CopyrightEvent()
{
	m_MetaEvent = MetaEvent::Type::Copyright;
	m_Copyright = "";
}

CopyrightEvent::CopyrightEvent(const std::string& c)
{
	m_MetaEvent = MetaEvent::Type::Copyright;
	m_Copyright = c;
}

TrackNameEvent::TrackNameEvent()
{
	m_MetaEvent = MetaEvent::Type::TrackName;
	m_TrackName = "";
}

TrackNameEvent::TrackNameEvent(const std::string& t)
{
	m_MetaEvent = MetaEvent::Type::TrackName;
	m_TrackName = t;
}

InstrumentEvent::InstrumentEvent()
{
	m_MetaEvent = MetaEvent::Type::Instrument;
	m_InstrumentName = "";
}

InstrumentEvent::InstrumentEvent(const std::string& i)
{
	m_MetaEvent = MetaEvent::Type::Instrument;
	m_InstrumentName = i;
}

LyricEvent::LyricEvent()
{
	m_MetaEvent = MetaEvent::Type::Lyric;
	m_Lyric = "";
}

LyricEvent::LyricEvent(const std::string& l)
{
	m_MetaEvent = MetaEvent::Type::Lyric;
	m_Lyric = l;
}

MarkerEvent::MarkerEvent()
{
	m_MetaEvent = MetaEvent::Type::Marker;
	m_Marker = "";
}

MarkerEvent::MarkerEvent(const std::string& m)
{
	m_MetaEvent = MetaEvent::Type::Marker;
	m_Marker = m;
}

CueEvent::CueEvent()
{
	m_MetaEvent = MetaEvent::Type::Cue;
	m_Cue = "";
}

CueEvent::CueEvent(const std::string& s)
{
	m_MetaEvent = MetaEvent::Type::Cue;
	m_Cue = s;
}


EndOfTrackEvent::EndOfTrackEvent()
{
	m_MetaEvent = MetaEvent::Type::EndOfTrack;
}

ChannelEvent::ChannelEvent()
{
	m_MetaEvent = MetaEvent::Type::Channel;
	m_Channel = 0;
}

ChannelEvent::ChannelEvent(const uint8_t& c)
{
	m_MetaEvent = MetaEvent::Type::Channel;
	m_Channel = c;
}

PortEvent::PortEvent()
{
	m_MetaEvent = MetaEvent::Type::Port;
	m_Port = 0;
}

PortEvent::PortEvent(const uint8_t& p)
{
	m_MetaEvent = MetaEvent::Type::Port;
	m_Port = p;
}

TempoEvent::TempoEvent()
{
	m_MetaEvent = MetaEvent::Type::Tempo;
	m_Tempo = Tempo();
}

TempoEvent::TempoEvent(const Tempo& t)
{
	m_MetaEvent = MetaEvent::Type::Tempo;
	m_Tempo = t;
}

SMPTEEvent::SMPTEEvent()
{
	m_MetaEvent = MetaEvent::Type::SMPTEOffset;
	m_SMPTE = SMPTEOffset();
}

SMPTEEvent::SMPTEEvent(const SMPTEOffset& smpte)
{
	m_MetaEvent = MetaEvent::Type::SMPTEOffset;
	m_SMPTE = smpte;
}

TimeSignatureEvent::TimeSignatureEvent()
{
	m_MetaEvent = MetaEvent::Type::TimeSignature;
	m_TimeSignature = TimeSignature();
}

TimeSignatureEvent::TimeSignatureEvent(const TimeSignature& ts)
{
	m_MetaEvent = MetaEvent::Type::TimeSignature;
	m_TimeSignature = ts;
}

ProprietaryEvent::ProprietaryEvent()
{
	m_MetaEvent = MetaEvent::Type::Proprietary;
}

SysexEvent::SysexEvent()
{

}

KeySignatureEvent::KeySignatureEvent()
{
	m_MetaEvent = Type::KeySignature;
}
