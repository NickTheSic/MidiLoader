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
	: m_Event {MetaEvent::Type::NotSet}
{
}

MetaEvent::MetaEvent(const MetaEvent& metaEvent)
{
	m_Event = metaEvent.m_Event;
}

MetaEvent::~MetaEvent()
{
}


//--------Tempo 
uint32_t MetaEvent::EventData::TempoT::Value()
{
	uint32_t t = 0;
	t |= t1 << 16;
	t |= t2 << 8;
	t |= t3;
	return t;
}

MetaEvent::EventData::TempoT MetaEvent::EventData::TempoT::operator=(const uint32_t& val)
{
	t1 = (val >> 16) & 0xff;
	t2 = (val >> 8) & 0xff;
	t3 = val & 0xff;
	return *this;
}


//------Event Data
MetaEvent::EventData::EventData()
	: m_SMPTEOffset{ 0 }
{

}

MetaEvent::EventData::EventData(const std::string& text)
{
	m_Text = text;
}

MetaEvent::EventData::~EventData()
{
}


//-----------Midi Track
MidiTrack::MidiTrack()
{
	m_TrackLength = 0;
}

MidiTrack::~MidiTrack()
{
}

uint32_t MidiTrack::GetTrackLength()
{
	return m_TrackLength;
}

void MidiTrack::SetTrackLength(uint32_t len)
{
	m_TrackLength = len;
}
