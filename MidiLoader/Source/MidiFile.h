#pragma once
#include <string>
#include <vector>

struct TrackEvent;

//namespace Midi

class MidiFile
{
	//temp public
public:
	std::vector<TrackEvent> m_TrackEvents;

public:
	MidiFile();
	MidiFile(const std::string& filename);

	~MidiFile();

	bool ParseData(const std::string& filename);
};

